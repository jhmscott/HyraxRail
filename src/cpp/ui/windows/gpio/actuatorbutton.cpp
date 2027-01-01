/**
 * @file        gpio/actuatorbutton.cpp
 * @brief       Graphics button to control an actuator
 * @author      Justin Scott
 * @date        2026-12-28
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <ui/app/actuators/resources.hpp>

#include <ui/windows/gpio/actuatorbutton.hpp>

#include <QSvgRenderer>

namespace ui::gpio
{

ActuatorButton::ActuatorButton (layout::Actuator    actuator,
                                QGraphicsItem*      parent) :
    SchemeGraphicsButton (actuators::resources::getIconInfo (actuator.getIcon ()).icon, parent),
    m_actuator (std::move (actuator))
    {
    setState (m_actuator.get ());
    setSize (utils::resources::ICON_SIZE_LARGE);

    // Updates button to reflect actuator state
    connect (&m_actuator,
             &layout::Actuator::stateChanged,
              this,
             &core::GraphicsButton::setState);

    // Updates actuator to reflect button state
    connect (this,
            &core::GraphicsButton::clicked,
            &m_actuator,
            &layout::Actuator::set);
    }

} // namespace ui::gpio
