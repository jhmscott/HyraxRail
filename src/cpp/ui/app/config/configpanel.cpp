/**
 * @file        config/configpanel.cpp
 * @brief       Panel for the settings tab of the main window
 * @author      Justin Scott
 * @date        2026-03-13
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <ui/app/config/configpanel.hpp>
#include <ui/app/config/controllergroup.hpp>
#include <ui/app/config/helpgroup.hpp>
#include <ui/app/config/notifygroup.hpp>

#include <QBoxLayout>

namespace ui::config
{
ConfigPanel::ConfigPanel (control::ControllerManager& controllers, QWidget* parent) :
    QWidget (parent)
    {
    QVBoxLayout* layout = new QVBoxLayout{ this };

    layout->addWidget (new ControllerGroup{ controllers, this });
    layout->addWidget (new NotifyGroup{ this });
    layout->addWidget (new HelpGroup{ this });

    layout->setAlignment (Qt::AlignTop);

    setLayout (layout);
    }
}
