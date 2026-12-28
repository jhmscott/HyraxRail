/**
 * @file        common/schemeicon.cpp
 * @brief       Common widget types that automatically update
 *              their icons whenever the color scheme changes
 * @author      Justin Scott
 * @date        2026-05-05
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <ui/core/schemeicon.hpp>
#include <ui/core/utils.hpp>

#include <QApplication>
#include <QStyleHints>


namespace ui::core
{

SchemeIconButton::SchemeIconButton (const utils::resources::Icon& icon, QWidget* parent) :
    QPushButton (icon.toIcon (qApp->styleHints ()->colorScheme ()), "", parent),
    m_icon (icon)
    {
    connect (qApp->styleHints (),
            &QStyleHints::colorSchemeChanged,
             this,
            &SchemeIconButton::colorSchemeChanged);
    }

void SchemeIconButton::setIcon (const utils::resources::Icon& icon)
    {
    m_icon = icon;
    QPushButton::setIcon (m_icon.toIcon (qApp->styleHints ()->colorScheme ()));
    }

void SchemeIconButton::colorSchemeChanged (Qt::ColorScheme scheme)
    {
    QPushButton::setIcon (m_icon.toIcon (scheme));
    }


SchemeTabWidget::SchemeTabWidget (QWidget* parent) :
    QTabWidget (parent)
    {
    connect (qApp->styleHints (),
            &QStyleHints::colorSchemeChanged,
             this,
            &SchemeTabWidget::colorSchemeChanged);
    }

int SchemeTabWidget::addTab (QWidget* widget, const utils::resources::Icon& icon)
    {
    int tabIdx = QTabWidget::addTab (widget,
                                     icon.toIcon (qApp->
                                                    styleHints ()->
                                                        colorScheme ()),
                                     "");

    m_icons.resize (tabIdx + 1);

    m_icons[tabIdx] = icon;

    return tabIdx;
    }

void SchemeTabWidget::tabRemoved (int index)
    {
    ASSERT_ARRAY_INDEX (index, m_icons.size ());
    m_icons.erase (m_icons.begin () + index);
    }

void SchemeTabWidget::colorSchemeChanged (Qt::ColorScheme scheme)
    {
    Q_ASSERT (Qt::ColorScheme::Unknown != scheme);

    for (int ii = 0; ii < m_icons.size (); ++ii)
        {
        setTabIcon (ii, m_icons[ii].toIcon (scheme));
        }
    }

SchemeTabBar::SchemeTabBar (QWidget* parent) :
    QTabBar (parent)
    {
    connect (qApp->styleHints (),
            &QStyleHints::colorSchemeChanged,
             this,
            &SchemeTabBar::colorSchemeChanged);
    }

int SchemeTabBar::addTab (const utils::resources::Icon& icon)
    {
    int tabIdx = QTabBar::addTab (icon.toIcon (qApp->
                                               styleHints ()->
                                               colorScheme ()),
                                   "");

    m_icons.resize (tabIdx + 1);

    m_icons[tabIdx] = icon;

    return tabIdx;
    }

void SchemeTabBar::tabRemoved (int index)
    {
    ASSERT_ARRAY_INDEX (index, m_icons.size ());
    m_icons.erase (m_icons.begin () + index);
    }


void SchemeTabBar::colorSchemeChanged (Qt::ColorScheme scheme)
    {
    Q_ASSERT (Qt::ColorScheme::Unknown != scheme);

    for (int ii = 0; ii < m_icons.size (); ++ii)
        {
        setTabIcon (ii, m_icons[ii].toIcon (scheme));
        }
    }

SchemeDialog::SchemeDialog (QWidget* parent) :
    QDialog (parent)
    {
    connect (qApp->styleHints (),
            &QStyleHints::colorSchemeChanged,
             this,
            &SchemeDialog::colorSchemeChanged);
    }

void SchemeDialog::setWindowIcon (const utils::resources::Icon& icon)
    {
    QDialog::setWindowIcon (icon.toIcon (qApp->
                                            styleHints ()->
                                                colorScheme ()));
    m_icon = icon;
    }



void SchemeDialog::colorSchemeChanged (Qt::ColorScheme scheme)
    {
    Q_ASSERT (Qt::ColorScheme::Unknown != scheme);

    if (m_icon)
        {
        QDialog::setWindowIcon (m_icon.toIcon (scheme));
        }
    }


SchemeWindow::SchemeWindow (QWidget* parent) :
    QMainWindow (parent)
    {
    connect (qApp->styleHints (),
            &QStyleHints::colorSchemeChanged,
             this,
            &SchemeWindow::colorSchemeChanged);
    }

void SchemeWindow::setWindowIcon (const utils::resources::Icon& icon)
    {
    QMainWindow::setWindowIcon (icon.toIcon (qApp->
                                                styleHints ()->
                                                    colorScheme ()));
    m_icon = icon;
    }

void SchemeWindow::colorSchemeChanged (Qt::ColorScheme scheme)
    {
    Q_ASSERT (Qt::ColorScheme::Unknown != scheme);

    if (m_icon)
        {
        QMainWindow::setWindowIcon (m_icon.toIcon (scheme));
        }
    }

SchemeComboBox::SchemeComboBox (QWidget* parent) :
    QComboBox (parent)
    {
    refreshStyleSheetOnColorSchemeChange (*this);

#ifdef Q_OS_ANDROID
    setIconSize (QSize{ 20, 20 });
#endif // Q_OS_ANDROID

    connect (qApp->styleHints (),
            &QStyleHints::colorSchemeChanged,
             this,
            &SchemeComboBox::colorSchemeChanged);

    }


void SchemeComboBox::insertItem (int                            idx,
                                 const utils::resources::Icon&  icon,
                                 const QString&                 text,
                                 const QVariant&                userData)
    {
    QComboBox::insertItem (idx,
                           icon.toIcon (qApp->
                                     styleHints ()->
                                     colorScheme ()),
                            text,
                            userData);

    // Store the source icon in user data, so we can update the scheme on the fly
    setItemData (idx, QVariant::fromValue (icon), schemeIcon);
    }

utils::resources::Icon SchemeComboBox::itemSchemeIcon (int idx) const
    {
    ASSERT_ARRAY_INDEX (idx, count ());

    return itemData (idx, schemeIcon).value<utils::resources::Icon> ();
    }

void SchemeComboBox::setItemSchemeIcon (int idx, const utils::resources::Icon& icon)
    {
    ASSERT_ARRAY_INDEX (idx, count ());

    setItemData (idx, QVariant::fromValue (icon), schemeIcon);
    setItemIcon (idx, icon.toIcon (qApp->styleHints ()->colorScheme ()));
    }

void SchemeComboBox::colorSchemeChanged (Qt::ColorScheme scheme)
    {
    Q_ASSERT (Qt::ColorScheme::Unknown != scheme);

    for (int ii = 0; ii < count (); ++ii)
        {
        utils::resources::Icon icon =
            itemData (ii, schemeIcon).value<utils::resources::Icon> ();

        setItemIcon (ii, icon.toIcon (scheme));
        }
    }

SchemeToolbar::SchemeToolbar (QWidget* parent) :
    QToolBar (parent)
    {
    connect (qApp->styleHints (),
            &QStyleHints::colorSchemeChanged,
             this,
            &SchemeToolbar::colorSchemeChanged);
    }

void SchemeToolbar::colorSchemeChanged (Qt::ColorScheme scheme)
    {
    for (QAction* action : actions ())
        {
        Q_CHECK_PTR (action);

        QVariant var = action->property (ICON_KEY);

        if (var.isValid () && var.canConvert<utils::resources::Icon> ())
            {
            action->setIcon (var.value<utils::resources::Icon> ().toIcon (scheme));
            }
        }
    }

SchemeGraphicsButton::SchemeGraphicsButton (utils::resources::Icon  icon,
                                            QGraphicsItem*          parent) :
    GraphicsButton (icon.toPaths (qApp->styleHints ()->colorScheme ()), parent),
    m_icon (std::move (icon))
    {
    connect (qApp->styleHints (),
            &QStyleHints::colorSchemeChanged,
             this,
            &SchemeGraphicsButton::colorSchemeChanged);
    }

void SchemeGraphicsButton::setIcon (utils::resources::Icon icon)
    {
    m_icon = std::move (icon);
    GraphicsButton::setIcon (m_icon.toPaths (qApp->styleHints ()->colorScheme ()));
    }

void SchemeGraphicsButton::colorSchemeChanged (Qt::ColorScheme scheme)
    {
    GraphicsButton::setIcon (m_icon.toPaths (scheme));
    }

} // namespace ui::common
