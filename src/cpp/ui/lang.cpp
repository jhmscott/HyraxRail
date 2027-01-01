/**
 * @file        ui/lang.hpp
 * @brief       Langauge and locale helpers
 * @author      Justin Scott
 * @date        2026-05-29
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <common.hpp>

#include <ui/lang.hpp>

#include <utils/log.hpp>
#include <utils/algorithm.hpp>

#include <QApplication>
#include <QGraphicsItem>
#include <QLibraryInfo>
#include <QTimer>

#ifdef Q_OS_WIN
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#endif // Q_OS_WIN

#ifdef Q_OS_APPLE
#include <../objective-c/lang.hpp>
#endif // Q_OS_APPLE

#ifdef Q_OS_ANDROID
#include <jni.h>
#include <QJniObject>
#endif // Q_OS_ANDROID

#ifdef NON_DROID_LINUX
#include <ui/lang_linux.hpp>
#endif // NON_DROID_LINUX


namespace ui::lang
{

Translator& Translator::instance ()
    {
    static Translator globalInstance;

    return globalInstance;
    }

Translator::Translator ()
    {
#ifdef NON_DROID_LINUX
    QObject::connect (&lang_linux::SystemLanguage::instance (),
                      &lang_linux::SystemLanguage::localeChanged,
                      utils::algorithm::bindMemFn (&Translator::setLocale, *this));
#endif
    }

void Translator::setLocale (const QLocale& locale)
    {
    QString translationLibrary = QLibraryInfo::path (QLibraryInfo::TranslationsPath);

    QLocale::setDefault (locale);

    if (QLocale::English == locale.language ())
        {
        qApp->removeTranslator (&m_sysTranslator);
        qApp->removeTranslator (&m_appTranslator);
        }
    // don't install translators if we're already in English
    else
        {
        if (m_sysTranslator.load (locale,
                                  "qt",
                                  "_",
                                  translationLibrary))
            {
            if (qApp->installTranslator (&m_sysTranslator))
                {
                qDebug () << "Installed qt_" << locale.name () << ".qm";
                }
            else
                {
                qDebug () << "Failed to install qt_" << locale.name () << ".qm";
                }
            }
        else
            {
            qDebug () << "No system translation for language" << locale.name ();
            }

        if (m_appTranslator.load (locale,
                                  "HyraxRail",
                                  "_",
                                  ":/translations"))
            {
            if (qApp->installTranslator (&m_appTranslator))
                {
                qDebug () << "Installed HyraxRail_" << locale.name () << ".qm";
                }
            else
                {
                qDebug () << "Failed to install HyraxRail_" << locale.name () << ".qm";
                }
            }
        else
            {
            qDebug () << "No app translation for language" << locale.name ();
            }
        }

    // Update the application name
    const QString appName = QObject::tr ("Hyrax Rail");

    QApplication::setApplicationDisplayName (appName);
    }

#ifdef Q_OS_APPLE
void Translator::onLanguageChanged ()
    {
    // Introduce a delay, because sometimes the locale returns the old value initially
    QTimer::singleShot (1000,
                        [this] () -> void
                        { setLocale (); });
    }
#endif // Q_OS_APPLE

QLocale system ()
    {
    QLocale locale;

#ifdef Q_OS_WIN
    wchar_t name[LOCALE_NAME_MAX_LENGTH];

    if (0 == GetUserDefaultLocaleName (name, std::size (name)))
        {
        logWinWarning (GetUserDefaultLocaleName);
        locale  = QLocale::system ();
        }
    else
        {
        locale = QLocale{ name };
        }
#endif // Q_OS_WIN

#ifdef Q_OS_APPLE
    locale = QLocale{ apple::systemLocale ().c_str () };
#endif // Q_OS_APPLE

#ifdef Q_OS_ANDROID
    QJniObject  mainActivity = QNativeInterface::QAndroidApplication::context ();
    QJniObject  localeStrObj = mainActivity.callMethod<jstring> ("getLocale");
    QString     localeStr    = localeStrObj.toString ();

    locale = QLocale{ localeStr };
#endif // Q_OS_ANDROID

#ifdef NON_DROID_LINUX
    locale = lang_linux::SystemLanguage::instance ().locale ();
#endif // NON_DROID_LINUX

    return locale;
    }

bool uses24HourFormat (const QLocale& locale)
    {
    QString timeFormat = locale.timeFormat (QLocale::ShortFormat);

    // If it contains 'H' (0-23 format) or doesn't contain 'a'/'p' (AM/PM markers), it's 24h
    return timeFormat.contains ('H') ||
       not timeFormat.contains ('a', Qt::CaseInsensitive);
    }



void GraphicsView::forwardEvent (QEvent* event)
    {
    Q_CHECK_PTR (event);

    QGraphicsScene* graphicScene = scene ();

    if (NULL != graphicScene)
        {
        for (QGraphicsItem* item : graphicScene->items ())
            {
            Q_CHECK_PTR (item);
            graphicScene->sendEvent (item, event);
            }
        }
    }

} // namespace ui::lang

#if defined (Q_OS_ANDROID) || defined (DOXYGEN)

extern "C"
{

///////////////////////////////////////////////////////////////////////////////
/// Native function, called by Java to notify the app of a locale change on
/// android
///
/// @param[in]  env     (unused) JNI environment
/// @param[in]  thisObj (unused) MainActivity java object
///
/// @see        ca.justinlab.hyraxrail.MainActivity.handleLocaleChange()
///
/// @ingroup    JNI_FUNC
///
///////////////////////////////////////////////////////////////////////////////
JNIEXPORT
void JNICALL Java_ca_justinlab_hyraxrail_MainActivity_handleLocaleChange (JNIEnv*   env,
                                                                          jobject   thisObj)
    {
    ui::lang::Translator::instance ().setLocale ();
    }
} // extern "C"

#endif //  defined (Q_OS_ANDROID) || defined (DOXYGEN)
