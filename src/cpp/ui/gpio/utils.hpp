/**
 * @file        gpio/utils.hpp
 * @brief       Common utilities and definitions for board viewer UI
 * @author      Justin Scott
 * @date        2026-12-05
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#pragma once

#include <layout/gpio.hpp>

namespace ui::gpio
{

/// Colors for the pin labels
inline constexpr Qt::GlobalColor PIN_COLORS[] =
    {
    Qt::blue,       ///< Actuator
    Qt::green,      ///< Sensor
    Qt::darkRed,    ///< Reserved
    Qt::darkGray    ///< Unused
    };
ASSERT_ARRAY_LENGTH (PIN_COLORS, layout::NUM_PIN_ASSIGNMENTS);

} // namespace ui::gpio
