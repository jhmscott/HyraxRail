/**
 * @file        ui/lang_linux.cpp
 * @brief       Desktop linux implemention for the system language utilities
 * @author      Justin Scott
 * @date        2026-12-13
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <ui/lang_linux.hpp>

#include <utils/string.hpp>

#include <QDir>
#include <QFile>
#include <QTextStream>

namespace ui::lang_linux
{
/// Locale config files, these are checked in descending order,
/// first found is used
///
static const QString CONFIG_FILES[] =
    {
    // User scope config files
    QDir::homePath () + "/.config/plasma-localerc", // KDE plasma based distros

    // System scope config files
    "/etc/locale.conf",                             // Systemd based distros
    "/etc/default/locale"                           // Early debian versions
    };


///////////////////////////////////////////////////////////////////////////////
/// Read a locale config file
///
/// @param[in]  path        Path to the config file
///
/// @return     Currently configured locale
///
//////////////////////////////////////////////////////////////////////////////
static QLocale readConfigFile (const QString& path)
    {
    QFile   file{ path };
    QLocale language;

    if (file.open (QIODeviceBase::ReadOnly))
        {
        QTextStream in{ &file };
        QString     contents = in.readAll ();

        std::string langStr{ utils::str::extract (contents.toStdString (),
                                                  "LANG=",
                                                  ".") };

        language = QLocale{ QString::fromUtf8 (langStr.data (),
                                               langStr.size ()) };
        }

    return language;
    }

SystemLanguage::SystemLanguage ()
    {
    for (const QString path : CONFIG_FILES)
        {
        if (QFile::exists (path))
            {
            m_locale = readConfigFile (path);
            m_monitor.addPath (path);
            break;
            }
        }

    connect (&m_monitor,
             &QFileSystemWatcher::fileChanged,
              this,
             &SystemLanguage::fileChanged);
    }

void SystemLanguage::fileChanged (const QString& path)
    {
    setLocale (readConfigFile (path));

    // ... So, the system appears to be updating this file by doing a file
    // move to ensure atomicity. However, this removes the file from the watcher,
    // as the original file is technically deleted(?). So we nned to re-add it
    //
    // Source: https://stackoverflow.com/questions/18300376/qt-qfilesystemwatcher-signal-filechanged-gets-emited-only-once
    //
    if (not m_monitor.files ().contains (path))
        {
        m_monitor.addPath (path);
        }
    }

} // namespace ui::lang_linux
