/**
 * @file        controller/worker.cpp
 * @brief       Network communication worker thread for
 *              model train control
 * @author      Justin Scott
 * @date        2026-01-11
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */


#include <control/controllers/worker.hpp>

#include <utils/os.hpp>

#include <sstream>

namespace control
{
ConnectionWorkerThread::ConnectionWorkerThread (std::string_view                controllerName,
                                                std::unique_ptr<ProtocolBase>&& proto) :
    m_proto (std::move (proto)),
    m_thread (QThread::create (std::bind (&ConnectionWorkerThread::loop, this)))
    {
    std::stringstream ss;

    Q_CHECK_PTR (m_proto);
    Q_CHECK_PTR (m_thread);

    ss << controllerName << " Network Worker Thread";

    m_thread->setObjectName (ss.str ().c_str ());
    m_proto->setOwnerThread (m_thread.get ());

    if (m_proto->isNetworkConnection ())
        {
        m_pinger.reset (new utils::Pinger{ m_proto->getIpAddress () });
        }

    m_thread->start ();
    m_cv.notify_all ();

    connect (qApp,
            &QGuiApplication::applicationStateChanged,
            &ConnectionWorkerThread::applicationStateChanged);
    }

ConnectionWorkerThread::~ConnectionWorkerThread ()
    {
    try
        {
        std::unique_lock lk (m_mtx);

        m_continue = false;

        // Wake up the thread to clear it's thread and exit;
        m_cv.notify_all ();

        lk.unlock ();

        // Wait for the thread to exit
        m_thread->wait ();
        }
    catch (...)
        {
        // Have to swallow this exception because it's a destructor
        }
    }

void ConnectionWorkerThread::waitForNetworkQueue () const
    {
    std::unique_lock lk{ m_mtx };

    m_emptySignal.wait (lk,
        [&] () -> bool
        { return m_taskQueue.empty () && std::nullopt == m_updateDeviceTask; });
    }

void ConnectionWorkerThread::updateDeviceInfo (utils::device::deviceInfo info)
    {
    std::unique_lock lk{ m_mtx };

    m_updateDeviceTask = std::move (info);

    m_cv.notify_all ();
    }

void ConnectionWorkerThread::loop ()
    {
    using namespace std::chrono_literals;

    const std::chrono::duration pingInterval     = 5000ms;
    const std::chrono::duration queueTimeout     = 1000ms;

    std::chrono::time_point<std::chrono::system_clock> lastPing;
    std::chrono::time_point<std::chrono::system_clock> lastEvent;

    while (m_continue)
        {
        const std::chrono::duration   eventInterval   = m_proto->getEventPollInterval ();
        const std::chrono::duration   waitInterval    = std::min (eventInterval, queueTimeout);

        {
        std::unique_lock lk (m_mtx);
        m_cv.wait_for (lk, waitInterval);

        if (m_updateDeviceTask.has_value ())
            {
            m_proto->setDeviceInfo (m_updateDeviceTask.value ());
            m_updateDeviceTask = std::nullopt;
            m_emptySignal.notify_all ();
            }
        }

        health  newHealth = m_health;

        if (m_suspended)
            {
            // Avoid doing network work while suspended
            }
        else if (m_proto->maintainConnection ())
            {
            if (NULL != m_pinger)
                {
                if (std::chrono::system_clock::now () - lastPing >= pingInterval)
                    {
                    auto res = m_pinger->ping ();

                    if (not res.success)
                        {
                        newHealth.level = HEALTH_DEAD;
                        }
                    else if (res.roundtrip <= 1ms)
                        {
                        newHealth.level = HEALTH_FULL;
                        }
                    else if (res.roundtrip <= 5ms)
                        {
                        newHealth.level = HEALTH_HIGH;
                        }
                    else if (res.roundtrip <= 10ms)
                        {
                        newHealth.level = HEALTH_MEDIUM;
                        }
                    else // (res.roundtrip > 10ms)
                        {
                        newHealth.level = HEALTH_LOW;
                        }

                    newHealth.ping = res.roundtrip;

                    lastPing = std::chrono::system_clock::now ();
                    }
                }
            else
                {
                newHealth = { HEALTH_CONNECTED, std::chrono::milliseconds{ 0 } };
                }

            if (std::chrono::system_clock::now () - lastEvent >= eventInterval)
                {
                lastEvent = std::chrono::system_clock::now ();
                }

            while (!m_taskQueue.empty ())
                {
                std::unique_ptr<TaskBase> task;

                {
                std::lock_guard lk{ m_mtx };
                task = std::move (m_taskQueue.front ());
                m_taskQueue.pop ();

                if (m_taskQueue.empty ())
                    {
                    m_emptySignal.notify_all ();
                    }
                }

                task->callContained (*m_proto);
                }
            }
        else
            {
            if (NULL == m_pinger)
                {
                newHealth = { HEALTH_DISCONNECTED, std::chrono::milliseconds{ 0 } };
                }
            else // If com port...
                {
                newHealth = { HEALTH_DEAD, std::chrono::milliseconds{ 0 } };
                }

            {
            std::lock_guard lk{ m_mtx };

            while (not m_taskQueue.empty () &&
                   std::chrono::system_clock::now () -
                   m_taskQueue.front ()->getCreationTime () > queueTimeout)
                {
                m_taskQueue.pop ();
                }

            m_emptySignal.notify_all ();
            }
            }

        if (newHealth != m_health)
            {
            std::lock_guard lk{ m_healthLock };
            m_health = newHealth;
            m_healthChange.notify_all ();
            }
        }

    // This needs to be destroyed on this thread
    m_proto.reset ();
    }

void ConnectionWorkerThread::applicationStateChanged (Qt::ApplicationState state)
    {
    std::lock_guard lk{ m_mtx };

    if (Qt::ApplicationSuspended == state)
        {
        m_suspended = true;
        }
    // If was suspended and isn't anymore
    // wake up the main thread to process
    else if (m_suspended)
        {
        m_suspended = false;
        m_cv.notify_all ();
        }
    }

}
