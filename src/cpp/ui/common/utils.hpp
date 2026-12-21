/**
 * @file        common/utils.hpp
 * @brief       Misc. UI helper functions
 * @author      Justin Scott
 * @date        2026-03-08
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */


#pragma once

#include <utils/qobj.hpp>

#include <QApplication>
#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QLayout>
#include <QLayoutItem>
#include <QMenu>
#include <QMenuBar>
#include <QPushButton>
#include <QStyleHints>

namespace ui::common
{

/// Internal namespace for UI utilities
namespace utils_internal
{
///////////////////////////////////////////////////////////////////////////////
/// Check that a variant is valid and contains a given type
///
/// @tparam     T           Type to check for
///
/// @param[in]  variant     Variant to check
///
/// @return     True if it contains that type
///
///////////////////////////////////////////////////////////////////////////////
template<class T>
bool checkVariant (const QVariant& variant)
    {
    return variant.isValid () && variant.canConvert<T> ();
    }

///////////////////////////////////////////////////////////////////////////////
/// Default string formatter
///
/// @tparam     T       Type to format
///
/// @param[in]  val     Value to format
///
/// @see        ui::common::fillCombobox()
///
///////////////////////////////////////////////////////////////////////////////
template<class T>
QString formatItem (const T& val)
    {
    return QString{ "%1" }.arg (val);
    }
} // namespace utils_internal


///////////////////////////////////////////////////////////////////////////////
/// Set the current item in a combobox to the first item with a given user data
///
/// @tparam         T       Type of user data
/// @tparam         Eq      Equal predicate type
///
/// @param[in,out]  cb      Combobox to set current item for
/// @param[in]      ud      User data
/// @param[in]      notify  True to trigger the currentIndexChanged() signal
///                         False not to
/// @param[in]      eq      Predicate to check if the user data matches ud
///                         Defaults to the == operator
///
///////////////////////////////////////////////////////////////////////////////
template<class T, class Eq = std::equal_to<T>>
void setComboBoxIndexByUserData (QComboBox& cb, const T& ud, bool notify = true, Eq eq = std::equal_to<T>{})
    {
    utils::qobj::SignalGuard grd{ cb, not notify };

    for (int ii = 0; ii < cb.count (); ++ii)
        {
        auto variant = cb.itemData (ii);

        if (utils_internal::checkVariant<T> (variant) &&
            eq (variant.value<T> (), ud))
            {
            cb.setCurrentIndex (ii);
            break;
            }
        }
    }

///////////////////////////////////////////////////////////////////////////////
/// Remove the first item in a combobox with a given user data
///
/// @tparam         T       Type of user data
/// @tparam         Eq      Equal predicate type
///
/// @param[in,out]  cb      Combobox to remove item from
/// @param[in]      ud      User data
/// @param[in]      eq      Predicate to check if the user data matches ud
///                         Defaults to the == operator
///
///////////////////////////////////////////////////////////////////////////////
template<class T, class Eq = std::equal_to<T>>
void removeComboBoxItemByUserData (QComboBox& cb, const T& ud, Eq eq = std::equal_to<T>{})
    {
    for (int ii = 0; ii < cb.count (); ++ii)
        {
        auto variant = cb.itemData (ii);

        if (utils_internal::checkVariant<T> (variant) &&
            eq (variant.value<T> (), ud))
            {
            auto variant = cb.itemData (ii);

            if constexpr(std::is_pointer_v<T>)
                {
                delete cb.itemData (ii).value<T> ();
                }

            cb.removeItem (ii);

            break;
            }
        }
    }

///////////////////////////////////////////////////////////////////////////////
/// Set the current item in a combobox to the first item with a given text
///
/// @param[in,out]  cb      Combobox to set current item for
/// @param[in]      text    Text of item to find and set
///
///////////////////////////////////////////////////////////////////////////////
inline void setComboBoxIndexByText (QComboBox& cb, const QString& text)
    {
    for (int ii = 0; ii < cb.count (); ++ii)
        {
        if (cb.itemText (ii) == text)
            {
            cb.setCurrentIndex (ii);
            break;
            }
        }
    }

///////////////////////////////////////////////////////////////////////////////
/// Setting a stylesheet results in the widget not automatically updating its
/// colors when the color scheme changes. Calling this function fixes this
/// by refreshing the style sheet when the color scheme changes. Call this
/// if you set the stylesheet for a widget
///
/// @param[in,out]  wdgt        Widget stylesheet was added to
///
///////////////////////////////////////////////////////////////////////////////
inline void refreshStyleSheetOnColorSchemeChange (QWidget& wdgt)
    {
    wdgt.connect (qApp->styleHints (),
                 &QStyleHints::colorSchemeChanged,
                 &wdgt,
                  [&wdgt] (Qt::ColorScheme scheme) -> void
                  { wdgt.setStyleSheet (wdgt.styleSheet ()); },
                  // This needs to execute AFTER all the other color scheme
                  // handlers, and queued connection ensures that
                  Qt::QueuedConnection);
    }

///////////////////////////////////////////////////////////////////////////////
/// Remove the frame from a widget
///
/// @param[in,out]  wdgt    Widget to remove frame from
///
///////////////////////////////////////////////////////////////////////////////
inline void makeFrameless (QWidget& wdgt)
    {
    const QMetaObject*  metaobj     = wdgt.metaObject ();
    QString             classname;

    // Follow up the object inheritance tree to the first standard QT widget
    do
        {
        classname   = metaobj->className ();
        metaobj     = metaobj->superClass ();
        } while ('Q' != classname[0] && NULL != metaobj);

    wdgt.setStyleSheet (wdgt.styleSheet ()                  +
                        " "                                 +
                        classname                           +
                        " { border: none; background: transparent; }");

    // We are adding a stylesheet, so we need to call this to not
    // break automatic colour scheme handling
    refreshStyleSheetOnColorSchemeChange (wdgt);
    }

///////////////////////////////////////////////////////////////////////////////
/// Remove a widget from a layout
///
/// @param[in,out]  layout  Layout to remove widget
/// @param[in]      nn      Index of widget to remove
///
///////////////////////////////////////////////////////////////////////////////
inline void removeWidgetFromLayout (QLayout& layout, uint nn)
    {
    ASSERT_ARRAY_INDEX (nn, static_cast<uint> (layout.count ()));

    QLayoutItem* item = layout.takeAt (nn);

    Q_CHECK_PTR (item);

    QWidget* widget = item->widget ();

    delete widget;
    delete item;
    }

///////////////////////////////////////////////////////////////////////////////
/// Remove all the items from a layout
///
/// @param[in,out]  layout      Layout to clear
/// @param[in]      free        (optional) True to free the removed widgets
///
///////////////////////////////////////////////////////////////////////////////
inline void clearLayout (QLayout& layout, bool free = true)
    {
    QLayoutItem*    item;
    QLayout*        childLayout;
    QWidget*        widget;

    while (NULL != (item = layout.takeAt (0)))
        {
        if (NULL != (widget = item->widget ()))
            {
            if (free)
                {
                delete widget;
                }
            }
        else if (NULL != (childLayout = item->layout ()))
            {
            clearLayout (*childLayout, free);
            }

        delete item;
        }
    }

///////////////////////////////////////////////////////////////////////////////
/// Remove all actions from a widget
///
/// @param[in,out]  wdgt        Widget to remove actions from
///
///////////////////////////////////////////////////////////////////////////////
inline void removeAllActions (QWidget& wdgt)
    {
    for (QAction* action : wdgt.actions ())
        {
        wdgt.removeAction (action);
        }
    }

///////////////////////////////////////////////////////////////////////////////
/// Set the label for a given text row in a form layout
///
/// @tparam         Field       Field type (QWidget or QLayout)
///
/// @param[in,out]  layout      Form layout to set the label text for
/// @param[in]      field       Which field to set the layout for
/// @param[in]      text        New text for layout
///
///////////////////////////////////////////////////////////////////////////////
template<class Field>
void setFormRowText (QFormLayout&   layout,
                     Field&         field,
                     const QString& text)
    {
    static_assert (std::is_base_of_v<QWidget, Field> ||
                   std::is_base_of_v<QLayout, Field>,
                   "Field must be a QWidget or QLayout");

    QWidget* label = layout.labelForField (&field);

    Q_CHECK_PTR (label);

    static_cast<QLabel*> (label)->setText (text);
    }


///////////////////////////////////////////////////////////////////////////////
/// Get the first top level widget instance of a particualar class
///
/// @tparam     T       Widget class
///
/// @return     Pointer to first top level instance of T, or NULL if none exist
///
///////////////////////////////////////////////////////////////////////////////
template<class T>
T* getTopLevelWidget ()
    {
    static_assert (std::is_base_of_v<QWidget, T>,
                   "T must be a widget type");

    QWidgetList widgets = QApplication::topLevelWidgets ();
    T*          widget  = NULL;

    auto it = std::find_if (widgets.begin (),
                            widgets.end (),
                            [] (const QWidget* widget) -> bool
                            { return NULL != qobject_cast<const T*> (widget); });

    if (widgets.end () != it)
        {
        widget = qobject_cast<T*> (*it);
        }

    return widget;
    }

///////////////////////////////////////////////////////////////////////////////
/// Refresh a combobox list without signalling. This empties and refills the
/// combobox and then sets the current index to the previous items new position.
/// This will only emit currentIndexChanged() if that previous item doesn't exist
/// in the new list
///
/// @tparam         Func        Refill callback function type
///
/// @param[in,out]  cb          Combobox to empty and refill
/// @param[in]      refill      Callback to fill the emptied combobox
///
///////////////////////////////////////////////////////////////////////////////
template<class Func>
void refreshComboboxItems (QComboBox& cb, Func&& refill)
    {
    QVariant    ud = cb.currentData ();
    int         newIdx;

    {
    utils::qobj::SignalGuard grd{ cb, true /* block */ };

    cb.clear ();
    refill ();

    newIdx = cb.findData (ud);

    if (newIdx >= 0)
        {
        cb.setCurrentIndex (newIdx);
        }
    }

    if (-1 == newIdx)
        {
        emit cb.currentIndexChanged (cb.currentIndex ());
        }
    }

///////////////////////////////////////////////////////////////////////////////
/// Set the text for a menu item
///
/// @param[in,out]  menu        Menu to set the text for
/// @param[in]      text        Menu text
///
///////////////////////////////////////////////////////////////////////////////
inline void setMenuItemText (QMenu& menu, const QString& text)
    {
    menu.menuAction ()->setText (text);
    }

///////////////////////////////////////////////////////////////////////////////
/// Set the menu item text by index
///
/// @param[in,out]  menu        Menu to set the item for
/// @param[in]      item        Index of menu item
/// @param[in]      text        Menu text
///
///////////////////////////////////////////////////////////////////////////////
inline void setMenuItemText (QMenu& menu, size_t item, const QString& text)
    {
    menu.actions ()[item]->setText (text);
    }

///////////////////////////////////////////////////////////////////////////////
/// Fill a combobox from a range of value, and stores the value in the item's
/// user data
///
/// @tparam         Range       Range type
/// @tparam         Func        Format function type
///
/// @param[in,out]  cb          Combobox to fill
/// @param[in]      range       Range to fill combobox from
/// @param[in]      format      (optional) Function to format the value
///
///////////////////////////////////////////////////////////////////////////////
template<class Range, class Func = decltype (utils_internal::formatItem<typename Range::value_type>)>
void fillCombobox (QComboBox&    cb,
                   const Range& range,
                   Func&&       format =
                        utils_internal::formatItem<typename Range::value_type>)
    {
    for (const auto& val : range)
        {
        cb.addItem (format (val),
                    QVariant::fromValue (val));
        }
    }


///////////////////////////////////////////////////////////////////////////////
/// Check if native menu bars are available on this platform
///
/// @return     true if native menu bars are available
///
///////////////////////////////////////////////////////////////////////////////
inline bool isNativeMenuAvailable ()
    {
    QMenuBar menubar;

    menubar.setNativeMenuBar (true);

    // According to the documentation, this always returns false if native menu bars
    // aren't available on this platform. Easy hack to tell if we have it without
    // platform dependent code
    //
    return menubar.isNativeMenuBar ();
    }

} // namespace ui::common

