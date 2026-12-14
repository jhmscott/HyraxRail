/**
 * @file        ui/lang_linux.hpp
 * @brief       Desktop linux implemention for the system language utilities
 * @author      Justin Scott
 * @date        2026-12-13
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#pragma once

#include <QFileSystemWatcher>
#include <QLocale>
#include <QObject>

/// Desktop linux language implementation
namespace ui::lang_linux
{

///////////////////////////////////////////////////////////////////////////////
/// Desktop Linux system language class, provides getter for the language on
/// the fly, and signal when it changes
///
/// @ingroup        SINGLETON
///
///////////////////////////////////////////////////////////////////////////////
class SystemLanguage : public QObject
    {
    Q_OBJECT
public:
    ///////////////////////////////////////////////////////////////////////////////
    /// Get the singleton instance
    ///
    /// @return     System language instance
    ///
    ///////////////////////////////////////////////////////////////////////////////
    static SystemLanguage& instance ()
        {
        static SystemLanguage singleton;
        return singleton;
        }

    ///////////////////////////////////////////////////////////////////////////////
    /// Get the current locale
    ///
    /// @return     System locale
    ///
    ///////////////////////////////////////////////////////////////////////////////
    QLocale locale () const { return m_locale;}

signals:
    ///////////////////////////////////////////////////////////////////////////////
    /// Signals the system language has changed
    ///
    /// @param[in]  locale      New System locale
    ///
    ///////////////////////////////////////////////////////////////////////////////
    void localeChanged (const QLocale& locale);

private:
    QFileSystemWatcher  m_monitor;  ///< Monitors the language config for changes
    QLocale             m_locale;   ///< Current language

    ///////////////////////////////////////////////////////////////////////////////
    /// Default constructor
    ///
    ///////////////////////////////////////////////////////////////////////////////
    SystemLanguage ();

    ///////////////////////////////////////////////////////////////////////////////
    /// Handle the config file changing
    ///
    /// @param[in]  path        Path to the modified locale file
    ///
    ///////////////////////////////////////////////////////////////////////////////
    void fileChanged (const QString& path);

    ///////////////////////////////////////////////////////////////////////////////
    /// Set the locale internally
    ///
    /// @param[in]  locale      New locale
    ///
    ///////////////////////////////////////////////////////////////////////////////
    void setLocale (const QLocale& locale)
        {
        m_locale = locale;
        emit localeChanged (locale);
        }
    };

} // namespace ui::lang_linux
