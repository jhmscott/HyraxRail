/**
 * @file        ui/lang.hpp
 * @brief       Langauge and locale helpers
 * @author      Justin Scott
 * @date        2026-05-29
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#pragma once


#ifdef Q_OS_APPLE
#include <../objective-c/lang.hpp>
#endif // Q_OS_APPLE

#include <QEvent>
#include <QGraphicsView>
#include <QLocale>
#include <QTranslator>

///////////////////////////////////////////////////////////////////////////////
/// Generates boiler plate to handle a language change. Only use if you aren't
/// already using QWidget::changeEvent()
///
/// @param[in]  base        Base class type
/// @param[in]  body        Body of language change handler
///
///////////////////////////////////////////////////////////////////////////////
#define UILANG_ON_CHANGE(base, body)                    \
    virtual void changeEvent (QEvent* event) override   \
        {                                               \
        Q_CHECK_PTR (event);                            \
        switch (event->type ())                         \
            {                                           \
            case QEvent::LanguageChange:                \
                {                                       \
                body;                                   \
                break;                                  \
                }                                       \
            default:                                    \
                break;                                  \
            }                                           \
        base::changeEvent (event);                      \
        }

///////////////////////////////////////////////////////////////////////////////
/// Generates boiler plate to handle a language change for a graphics item.
/// Only use if you aren't already using QGraphicsItem::sceneEvent(). Note your
/// graphics view must inherit from ui::lang::GraphicsView
///
/// @param[in]  base        Base class type
/// @param[in]  body        Body of language change handler
///
/// @see        ui::lang::GraphicsView
///
///////////////////////////////////////////////////////////////////////////////
#define UILANG_GRAPHICS_ON_CHANGE(base, body)           \
    virtual bool sceneEvent (QEvent* event) override    \
        {                                               \
        Q_CHECK_PTR (event);                            \
        bool rc;                                        \
        switch (event->type ())                         \
            {                                           \
            case QEvent::LanguageChange:                \
                {                                       \
                body;                                   \
                update ();                              \
                rc = true;                              \
                break;                                  \
                }                                       \
            default:                                    \
                {                                       \
                rc = base::sceneEvent (event);          \
                break;                                  \
                }                                       \
            }                                           \
        return rc;                                      \
        }

/// UI Language utilities
namespace ui::lang
{

///////////////////////////////////////////////////////////////////////////////
/// Get the system locale. Unlike QLocale::system(), this will get the system
/// language dynamically, meaning it can be used if the language changes after
/// the app starts
///
/// @return     System locale
///
///////////////////////////////////////////////////////////////////////////////
QLocale system ();

///////////////////////////////////////////////////////////////////////////////
/// A graphics view that forwards language change events to it's graphics items.
/// Translatable items can receive this implement by adding a QEvent::LanguageChange
/// case in your sceneEvent() functions, or use UILANG_GRAPHICS_ON_CHANGE() if
/// you don't need to handle other scene events
///
/// @see    UILANG_GRAPHICS_ON_CHANGE()
///
///////////////////////////////////////////////////////////////////////////////
class GraphicsView : public QGraphicsView
    {
public:
    using QGraphicsView::QGraphicsView;

protected:
    UILANG_ON_CHANGE (QGraphicsView, forwardEvent (event))

private:
    ///////////////////////////////////////////////////////////////////////////////
    /// Forward an event to all items in this view
    ///
    /// @param[in]  event       Event to forward
    ///
    ///////////////////////////////////////////////////////////////////////////////
    void forwardEvent (QEvent* event);
    };

///////////////////////////////////////////////////////////////////////////////
/// Singleton to manage the app translators
///
/// @ingroup    SINGLETON
///
///////////////////////////////////////////////////////////////////////////////
class Translator
#ifdef Q_OS_APPLE
    : private apple::LanguageClient
#endif // Q_OS_APPLE
    {
public:
    // Non copyable
    Translator (const Translator&) = delete;
    Translator& operator= (const Translator&) = delete;

    // non movable
    Translator (Translator&&) = delete;
    Translator& operator= (Translator&&) = delete;

    ///////////////////////////////////////////////////////////////////////////////
    /// Get the translator singleton instance
    ///
    /// @return     Singleton instance
    ///
    ///////////////////////////////////////////////////////////////////////////////
    static Translator& instance ();

    ///////////////////////////////////////////////////////////////////////////////
    /// Update the translators to a new locale
    ///
    /// @param[in]  locale      (optional) New locale. Defaults to system locale
    ///
    ///////////////////////////////////////////////////////////////////////////////
    void setLocale (const QLocale& locale = system ());

private:
    QTranslator     m_sysTranslator;    ///< QT translator
    QTranslator     m_appTranslator;    ///< App translator

    ///////////////////////////////////////////////////////////////////////////////
    /// Default constructor. Private to ensure singleton
    ///
    ///////////////////////////////////////////////////////////////////////////////
    Translator ();

#ifdef Q_OS_APPLE
    ///////////////////////////////////////////////////////////////////////////////
    /// Handle the langauge change notification on mac
    ///
    ///////////////////////////////////////////////////////////////////////////////
    virtual void onLanguageChanged () override;
#endif // Q_OS_APPLE
    };

///////////////////////////////////////////////////////////////////////////////
/// Check if a given local uses a 24 hour or 12 hour clock format
///
/// @param[in]  locale      Locale to check
///
/// @return     True if locale uses a 24 hour format
///             False if locale uses a 12 hour format
///
///////////////////////////////////////////////////////////////////////////////
bool uses24HourFormat (const QLocale& locale);

} // namespace ui::lang
