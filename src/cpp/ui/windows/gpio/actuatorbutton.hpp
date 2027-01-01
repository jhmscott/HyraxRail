/**
 * @file        gpio/actuatorbutton.hpp
 * @brief       Graphics button to control an actuator
 * @author      Justin Scott
 * @date        2026-12-28
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#pragma once

#include <layout/actuator.hpp>

#include <ui/core/schemeicon.hpp>

namespace ui::gpio
{

///////////////////////////////////////////////////////////////////////////////
/// Graphics button to control an actuator
///
///////////////////////////////////////////////////////////////////////////////
class ActuatorButton : public core::SchemeGraphicsButton
    {
public:
    ///////////////////////////////////////////////////////////////////////////////
    /// Constructor
    ///
    /// @param[in]  actuator    Actuator to control
    /// @param[in]  parent      Parent graphics item
    ///
    ///////////////////////////////////////////////////////////////////////////////
    explicit ActuatorButton (layout::Actuator actuator, QGraphicsItem* parent = NULL);

private:
    layout::Actuator m_actuator;    ///< Actuator we are controlling
    };

} // namespace ui::gpio
