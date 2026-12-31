/**
 * @file        layout/gpio.hpp
 * @brief       GPIO controller and related types
 * @author      Justin Scott
 * @date        2026-12-05
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#pragma once

#include <common.hpp>

#include <layout/actuator.hpp>
#include <layout/sensor.hpp>

#include <utils/polymorphic.hpp>

#include <QIcon>
#include <QPoint>
#include <QString>

#include <bitset>
#include <vector>

namespace layout
{
/// Capability that a GPIO pin can have
enum gpioCapabilityType : uint8_t
    {
    GPIO_DIGITAL_IN,        ///< Digital input
    GPIO_DIGITAL_OUT,       ///< Digital output
    GPIO_DIGITAL_IN_OUT,    ///< Digital input/output
    GPIO_PWM,               ///< Pulse width modulation
    GPIO_ANALOG_IN,         ///< Analog (ADC) input
    GPIO_ANALOG_OUT,        ///< Analog (DAC) output
    GPIO_SPI,               ///< Serial Peripheral Interface
    GPIO_I2C,               ///< Inter-Intergrated Circuit
    GPIO_UART,              ///< Universal Asynchronous Receiver/Transmitter (Serial)

    NUM_GPIO_CAPABILITIES   ///< Delimiter only
    };

/// SPI pin types
enum spiPin : uint8_t
    {
    SPI_MISO,   ///< Master in, slave out
    SPI_MOSI,   ///< Master out, slave in
    SPI_SCLK,   ///< Clock
    SPI_SS,     ///< Slave select

    NUM_SPI     ///< Delimiter only
    };

/// UART pin types
enum uartPin : uint8_t
    {
    UART_TX,    ///< Transmit
    UART_RX,    ///< Receive
    UART_CTS,   ///< Clear to send
    UART_RTS,   ///< Return to send
    UART_DTR,   ///< Data terminal ready

    NUM_UART    ///< Delimeter only
    };

/// I2C pin types
enum i2cPin : uint8_t
    {
    I2C_SDA,    ///< Serial data
    I2C_SCL,    ///< Serial clock

    NUM_I2C     ///< Delimiter only
    };

///////////////////////////////////////////////////////////////////////////////
/// Role assigned to the pin. Keep in sync with gpio::assignee_t
///
/// @see    layout::gpio::assignee_t
///
///////////////////////////////////////////////////////////////////////////////
enum pinAssignment : uint8_t
    {
    PIN_ACTUATOR,       ///< Controlling an actuator
                        ///   @see layout::Actuator
    PIN_SENSOR,         ///< Reading a sensor
                        ///  @see layout::sensorPort
    PIN_RESERVED,       ///< Not available for use; reserved for another purpose
                        ///  @see layout::gpio::reserved_t
    PIN_UNUSED,         ///< Not currently in use; available for assignment
                        ///  @see layout::gpio::unused_t

    NUM_PIN_ASSIGNMENTS ///< Delimiter only
    };

/// Direction to orient the pin label in
enum class cardinalDirection : uint8_t
    {
    NORTH,  ///< North,
    EAST,   ///< East
    SOUTH,  ///< South
    WEST    ///< West
    };

/// Resolution of an analog <-> digital conversion device
struct resolution
    {
    uint32_t    sampling;   ///< Sampling frequency in hertz
    uint8_t     bits;       ///< Resolution in bits
    };

/// Base class for a pin capability
struct gpioCapability
    {
    gpioCapabilityType type;

    constexpr gpioCapability (gpioCapabilityType type) :
        type (type)
        {
        Q_ASSERT (NUM_GPIO_CAPABILITIES != type);
        }

    ///////////////////////////////////////////////////////////////////////////////
    /// Format this capability as a text string
    ///
    /// @return     Capability text
    ///
    ///////////////////////////////////////////////////////////////////////////////
    virtual QString format () const;
    };

/// UART pin capability
struct uartCapability : gpioCapability
    {
    uartPin     which;      ///< Which pin in the UART port this corresponds to
    int8_t      instance;   ///< UART port instance. -1 indicates this is the only instance

    ///////////////////////////////////////////////////////////////////////////////
    /// Constructor
    ///
    /// @param[in]  pin         Which pin this corresponds
    /// @param[in]  instance    UART port instance.
    ///                         -1 indicates this is the only instance
    ///
    ///////////////////////////////////////////////////////////////////////////////
    constexpr explicit uartCapability (uartPin pin, int8_t instance = -1) :
        gpioCapability (GPIO_UART),
        which (pin),
        instance (instance)
        {}

    ///////////////////////////////////////////////////////////////////////////////
    /// Format this capability as a text string
    ///
    /// @return     Capability text
    ///
    ///////////////////////////////////////////////////////////////////////////////
    QString format () const override;
    };

/// SPI pin capability
struct spiCapability : gpioCapability
    {
    spiPin      which;      ///< Which pin in the SPI port this corresponds to
    int8_t      instance;   ///< SPI port instance. -1 indicates this is the only instance

    ///////////////////////////////////////////////////////////////////////////////
    /// Constructor
    ///
    /// @param[in]  pin         Which pin this corresponds
    /// @param[in]  instance    SPI port instance.
    ///                         -1 indicates this is the only instance
    ///
    ///////////////////////////////////////////////////////////////////////////////
    constexpr explicit spiCapability (spiPin pin, int8_t instance = -1) :
        gpioCapability (GPIO_SPI),
        which (pin),
        instance (instance)
        {}

    ///////////////////////////////////////////////////////////////////////////////
    /// Format this capability as a text string
    ///
    /// @return     Capability text
    ///
    ///////////////////////////////////////////////////////////////////////////////
    QString format () const override;
    };

/// I2C pin capability
struct i2cCapability : gpioCapability
    {
    i2cPin      which;      ///< Which pin in the I2C port this corresponds to
    int8_t      instance;   ///< I2C port instance. -1 indicates this is the only instance

    ///////////////////////////////////////////////////////////////////////////////
    /// Constructor
    ///
    /// @param[in]  pin         Which pin this corresponds
    /// @param[in]  instance    I2C port instance.
    ///                         -1 indicates this is the only instance
    ///
    ///////////////////////////////////////////////////////////////////////////////
    constexpr explicit i2cCapability (i2cPin pin, int8_t instance = -1) :
        gpioCapability (GPIO_I2C),
        which (pin),
        instance (instance)
        {}

    ///////////////////////////////////////////////////////////////////////////////
    /// Format this capability as a text string
    ///
    /// @return     Capability text
    ///
    ///////////////////////////////////////////////////////////////////////////////
    QString format () const override;
    };

/// Analog input, output or PWM capability
struct analogCapability : gpioCapability
    {
    resolution res; ///< Resolution of the conversion

    ///////////////////////////////////////////////////////////////////////////////
    /// Constructor
    ///
    /// @param[in]  type    Pin type (GPIO_PRM, GPIO_ANALOG_IN, GPIO_ANALOG_OUT)
    /// @param[in]  res     Resolution of the converted
    ///
    ///////////////////////////////////////////////////////////////////////////////
    constexpr analogCapability (gpioCapabilityType type, const resolution& res) :
        gpioCapability (type),
        res (res)
        {
        Q_ASSERT (GPIO_PWM == type || GPIO_ANALOG_IN == type || GPIO_ANALOG_OUT == type);
        }

    ///////////////////////////////////////////////////////////////////////////////
    /// Constructor
    ///
    /// @param[in]  type        Pin type (GPIO_PRM, GPIO_ANALOG_IN, GPIO_ANALOG_OUT)
    /// @param[in]  sampling    Sampling rate of the converter in Hz
    /// @param[in]  bits        Resolution of the converter in bits
    ///
    ///////////////////////////////////////////////////////////////////////////////
    constexpr analogCapability (gpioCapabilityType type, uint32_t sampling, uint8_t bits) :
        analogCapability (type, { sampling, bits })
        {}

    ///////////////////////////////////////////////////////////////////////////////
    /// Format this capability as a text string
    ///
    /// @return     Capability text
    ///
    ///////////////////////////////////////////////////////////////////////////////
    QString format () const override;
    };

/// List of possible capabilities a pin could have
using capabilityList = std::vector<utils::Polymorphic<gpioCapability>>;

/// Pin information
struct pin_t
    {
    capabilityList      capabilities;                       ///< List of pin capabilities
    QString             name    = "";                       ///< Name of the pin
    QPoint              pos;                                ///< Position of the pin on the board
    cardinalDirection   dir     = cardinalDirection::NORTH; ///< Orientation of the pin's label
    };

/// Represents a pin that's been assigned
struct gpio_t
    {
    struct reserved_t{};    ///< Placeholder type for a reserved pin
    struct unused_t{};      ///< Placeholder type for an unused pin

    /// What the pin is assigned to
    using assignee_t = std::variant<Actuator, sensorPort, reserved_t, unused_t>;
    ASSERT_VARIANT_SIZE (assignee_t, NUM_PIN_ASSIGNMENTS);

    static constexpr reserved_t reserved_v{};   ///< Convience value for a reserved pin
    static constexpr unused_t   unused_v{};     ///< Convience value for an unused pin

    pin_t       pin;                            ///< Pin information
    assignee_t  assignee    = unused_v;         ///< What this pin is assigned to do

    ///////////////////////////////////////////////////////////////////////////////
    /// Get the type of pin assignment
    ///
    /// @return     Pin assignment type
    ///
    ///////////////////////////////////////////////////////////////////////////////
    [[nodiscard]] pinAssignment getAssignment () const
        { return static_cast<pinAssignment> (assignee.index ()); }
    };

/// Represents a controller board
struct board
    {
    QIcon               icon;   ///< Icon for the board
    QString             model;  ///< Name of the board model
    std::vector<gpio_t> gpio;   ///< List of GPIO
    };

inline const utils::Polymorphic<gpioCapability> DIGITAL_INPUT{ gpioCapability{ GPIO_DIGITAL_IN } };
inline const utils::Polymorphic<gpioCapability> DIGITAL_OUTPUT{ gpioCapability{ GPIO_DIGITAL_OUT } };
inline const utils::Polymorphic<gpioCapability> DIGITAL_INOUT{ gpioCapability{ GPIO_DIGITAL_IN_OUT } };

///////////////////////////////////////////////////////////////////////////////
/// Format a pin's capabilities for display
///
/// @param[in]  capabilities        List of capabilities
///
/// @return     Formatted text
///
///////////////////////////////////////////////////////////////////////////////
QString formatCapabilities (const capabilityList& capabilities);

} // namespace layout
