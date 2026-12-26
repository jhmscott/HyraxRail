/**
 * @file        clock/addbtn.cpp
 * @brief       Add item button widget
 * @author      Justin Scott
 * @date        2026-06-05
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <ui/core/addbtn.hpp>
#include <ui/core/pointedwidget.hpp>
#include <ui/core/utils.hpp>

#include <QBoxLayout>

namespace ui::core
{
AddButton::AddButton (QWidget* parent) :
    QWidget (parent)
    {
    QHBoxLayout* layout     = new QHBoxLayout{ this };
    QPushButton* plusIcon   = new core::PointedIconButton{ "misc/plus", this };

    m_plusLabel = new QLabel{ this };


    plusIcon->setIconSize (utils::resources::ICON_SIZE_NORMAL);
    plusIcon->setSizePolicy (QSizePolicy::Maximum,
                             QSizePolicy::Maximum);


    core::makeFrameless (*plusIcon);

    layout->addWidget (plusIcon);
    layout->addWidget (m_plusLabel);
    layout->setAlignment (Qt::AlignLeft);


    QFont font = QApplication::font ();

    font.setPixelSize (utils::resources::FONT_SIZE_LARGE);

    m_plusLabel->setFont (font);

    connect (plusIcon,
            &QPushButton::released,
             this,
            &AddButton::addPressed);
    layout->setContentsMargins (0, 0, 0, 0);
    setContentsMargins (0, 0, 0, 0);
    setLayout (layout);
    }
}
