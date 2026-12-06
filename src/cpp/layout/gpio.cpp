/**
 * @file        layout/gpio.hpp
 * @brief       GPIO controller and related types
 * @author      Justin Scott
 * @date        2026-12-05
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <layout/gpio.hpp>

#include <QObject>

namespace layout
{

QString gpioCapability::format () const
    {
    const QString NAMES[] =
        {
        QObject::tr ("Digital Input"),
        QObject::tr ("Digital Output"),
        QObject::tr ("Digital Input/Output"),
        "PWM",
        QObject::tr ("Analog Input"),
        QObject::tr ("Analog Output"),
        "SPI",
        "I2C",
        "UART"
        };
    ASSERT_ARRAY_LENGTH (NAMES, NUM_GPIO_CAPABILITIES);

    ASSERT_ARRAY_INDEX (type, NUM_GPIO_CAPABILITIES);

    return NAMES[type];
    }

QString uartCapability::format () const
    {
    static const QString PINS[] =
        {
        "TX",
        "RX",
        "CTS",
        "RTS",
        "DTR"
        };
    ASSERT_ARRAY_LENGTH (PINS, NUM_UART);

    ASSERT_ARRAY_INDEX (which, NUM_UART);

    if (instance >= 0)
        {
        return gpioCapability::format () + QString{ ": %1%2" }.arg (PINS[which]).arg ((int) instance);
        }
    else
        {
        return gpioCapability::format () + QString{ ": %1" }.arg (PINS[which]);
        }
    }

QString spiCapability::format () const
    {
    static const QString PINS[] =
        {
        "MISO",
        "MOSI",
        "SCLK",
        "SS"
        };
    ASSERT_ARRAY_LENGTH (PINS, NUM_SPI);

    ASSERT_ARRAY_INDEX (which, NUM_SPI);

    if (instance >= 0)
        {
        return gpioCapability::format () + QString{ ": %1%2" }.arg (PINS[which]).arg ((int) instance);
        }
    else
        {
        return gpioCapability::format () + QString{ ": %1" }.arg (PINS[which]);
        }
    }

QString i2cCapability::format () const
    {
    static const QString PINS[] =
        {
        "SDA",
        "SCL"
        };
    ASSERT_ARRAY_LENGTH (PINS, NUM_I2C);

    ASSERT_ARRAY_INDEX (which, NUM_I2C);

    if (instance >= 0)
        {
        return gpioCapability::format () + QString{ ": %1%2" }.arg (PINS[which]).arg ((int) instance);
        }
    else
        {
        return gpioCapability::format () + QString{ ": %1" }.arg (PINS[which]);
        }
    }

QString analogCapability::format () const
    {
    return gpioCapability::format () + QString{ ": %1-bit at %2Hz" }.arg ((int) res.bits, res.sampling);
    }

QString formatCapabilities (const capabilityList& capabilities)
    {
    QString formatted = QObject::tr ("Capabilities:") + "\n";

    for (const auto& capability : capabilities)
        {
        formatted += QString{ " ● %1\n" }.arg (capability->format ());
        }

    return formatted;
    }

} // namespace layout
