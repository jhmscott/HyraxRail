/**
 * @file        gpio/pininfo.cpp
 * @brief       Extended pin information
 * @author      Justin Scott
 * @date        2026-12-06
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <ui/app/actuators/actuatorbutton.hpp>

#include <ui/windows/gpio/pininfo.hpp>
#include <ui/windows/gpio/utils.hpp>

#include <ui/app/sensors/sensorstate.hpp>

#include <QGraphicsTextItem>
#include <QGraphicsProxyWidget>

namespace ui::gpio
{

PinInfo::PinInfo (const layout::gpio_t& gpio, QGraphicsItem* parent) :
    QGraphicsObject (parent),
    m_gpio (gpio)
    {
    m_text = new QGraphicsTextItem{ this };

    m_text->setDefaultTextColor (Qt::black);

    switch (m_gpio.getAssignment ())
        {
        case layout::PIN_SENSOR:
            {
            auto& [sensor, port] = std::get<layout::sensorPort> (m_gpio.assignee);

            m_widget = new QGraphicsProxyWidget{ this };
            m_widget->setWidget (new sensors::SensorDisplayState{ sensor, port, 10, NULL });
            break;
            }

#if 0
        case layout::PIN_ACTUATOR:
            {
            auto& actuator = std::get<layout::Actuator> (m_gpio.assignee);

            m_widget = new QGraphicsProxyWidget{ this };
            m_widget->setWidget (new actuators::ActuatorButton{ actuator, NULL });
            break;
            }
#endif
        default:
            break;
        }

    if (NULL != m_widget)
        {
        QPalette pal = m_widget->palette ();

        pal.setBrush (QPalette::Window, PIN_COLORS[m_gpio.getAssignment ()]);

        m_widget->setAutoFillBackground (true);
        m_widget->setPalette (pal);
        m_widget->setPos (boundingRect ().center ().x () -
                          m_widget->boundingRect ().width () / 2,
                          boundingRect ().bottom () -
                          m_widget->boundingRect ().height ());
        }

    setText ();
    }

void PinInfo::setText ()
    {
    m_text->setPlainText (m_gpio.pin.name + "\n\n" + layout::formatCapabilities (m_gpio.pin.capabilities));
    }

} // namespace ui::gpio
