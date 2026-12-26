/**
 * @file        config/controllergroup.cpp
 * @brief       Group box for the controller settings
 * @author      Justin Scott
 * @date        2026-03-13
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <ui/core/hovericon.hpp>
#include <ui/core/pointedwidget.hpp>
#include <ui/core/seperator.hpp>

#include <ui/app/config/controllergroup.hpp>
#include <ui/app/controllerinfo.hpp>
#include <ui/app/config/dialog.hpp>

#include <QApplication>
#include <QBoxLayout>
#include <QLabel>

namespace ui::config
{

ControllerGroup::ControllerGroup (control::ControllerManager&   controllers,
                                  QWidget*                      parent) :
    QGroupBox (parent),
    m_controllers (controllers)
    {
    QVBoxLayout* layout = new QVBoxLayout{ this };

    setLayout (layout);

    for (control::ControllerBase& controller : controllers)
        {
        addControllerInfo (controller);
        }

    m_plusLabel = new core::AddButton{ this };

    layout->addWidget (m_plusLabel);
    m_hasAddController = true;

    setLabels ();

    connect (m_plusLabel,
            &core::AddButton::addPressed,
             this,
            &ControllerGroup::addController);

    connect (&m_controllers,
             &control::ControllerManager::controllerAdded,
              this,
             &ControllerGroup::addControllerInfo);

    connect (&m_controllers,
             &control::ControllerManager::controllerDeleted,
              this,
             &ControllerGroup::onControllerDeleted);

    setSizePolicy (QSizePolicy::Minimum, QSizePolicy::Maximum);
    }

void ControllerGroup::addControllerInfo (control::ControllerBase& controller)
    {
    QVBoxLayout* myLayout = static_cast<QVBoxLayout*> (layout ());

    ui::ControllerInfo* info = new ui::ControllerInfo{ m_controllers, &controller, this, true };

    if (m_hasAddController)
        {
        myLayout->insertWidget (myLayout->count () - 1, info);
        myLayout->insertWidget (myLayout->count () - 1, new core::Separator{ this });
        }
    else
        {
        myLayout->addWidget (info);
        myLayout->addWidget (new core::Separator{ this });
        }

    }

void ControllerGroup::addController ()
    {
    Dialog::create (this, m_controllers);
    }

void ControllerGroup::setLabels ()
    {
    m_plusLabel->setLabelText (tr ("New Controller"));
    setTitle (tr ("Controllers"));
    }

void ControllerGroup::onControllerDeleted (const control::ControllerBase& controller)
    {
    auto controllerWidgets = findChildren<ControllerInfo*> ();

    auto it = std::find_if (controllerWidgets.begin (),
                            controllerWidgets.end (),
                            [&controller] (ControllerInfo* wdgt) -> bool
                            { return wdgt->getController () == &controller; });

    if (controllerWidgets.end () != it)
        {
        int idx = layout ()->indexOf (*it);

        // Remove both the controller info and the spacer
        core::removeWidgetFromLayout (*layout (), idx + 1);
        core::removeWidgetFromLayout (*layout (), idx);
        }
    }
}
