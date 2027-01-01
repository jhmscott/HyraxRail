/**
 * @file        gpio/dialog.cpp
 * @brief       Board viewer dialog
 * @author      Justin Scott
 * @date        2026-12-04
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <ui/windows/gpio/boardview.hpp>
#include <ui/windows/gpio/dialog.hpp>
#include <ui/windows/gpio/pinlabel.hpp>

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QOpenGLWidget>
#include <QGraphicsSvgItem>

namespace ui::gpio
{

static const layout::pin_t ARDUINO_MEGA_2560_PINS[] =
    {
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT,
            utils::Polymorphic<layout::gpioCapability>{ layout::uartCapability{ layout::UART_RX, 0 } }
            },
        "0",
        { 198, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT,
            utils::Polymorphic<layout::gpioCapability>{ layout::uartCapability{ layout::UART_TX, 0 } }
            },
        "1",
        { 191, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT
            },
        "2",
        { 184, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT
            },
        "3",
        { 176, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT
            },
        "4",
        { 169, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT
            },
        "5",
        { 161, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT
            },
        "6",
        { 154, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT
            },
        "7",
        { 147, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT
            },
        "8",
        { 135, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT
            },
        "9",
        { 128, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT
            },
        "10",
        { 121, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT
            },
        "11",
        { 114, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT
            },
        "12",
        { 107, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT
            },
        "13",
        { 100, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT,
            utils::Polymorphic<layout::gpioCapability>{ layout::uartCapability{ layout::UART_TX, 3 } }
            },
        "14",
        { 212, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT,
            utils::Polymorphic<layout::gpioCapability>{ layout::uartCapability{ layout::UART_RX, 3 } }
            },
        "15",
        { 219, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT,
            utils::Polymorphic<layout::gpioCapability>{ layout::uartCapability{ layout::UART_TX, 2 } }
            },
        "16",
        { 226, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT,
            utils::Polymorphic<layout::gpioCapability>{ layout::uartCapability{ layout::UART_RX, 2 } }
            },
        "17",
        { 233, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT,
            utils::Polymorphic<layout::gpioCapability>{ layout::uartCapability{ layout::UART_TX, 1 } }
            },
        "18",
        { 241, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT,
            utils::Polymorphic<layout::gpioCapability>{ layout::uartCapability{ layout::UART_RX, 1 } }
            },
        "19",
        { 248, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT,
            utils::Polymorphic<layout::gpioCapability>{ layout::i2cCapability{ layout::I2C_SDA } }
            },
        "20",
        { 255, 7 },
        layout::cardinalDirection::NORTH
        },
        {
        layout::capabilityList
            {
            layout::DIGITAL_INOUT,
            utils::Polymorphic<layout::gpioCapability>{ layout::i2cCapability{ layout::I2C_SCL } }
            },
        "21",
        { 262, 7 },
        layout::cardinalDirection::NORTH
        },
    };

BoardDialog::BoardDialog (QWidget* parent) :
    core::SchemeWindow (parent)
    {
    QGraphicsScene*         scene   = new QGraphicsScene{ this };
    core::SchemeToolbar*  toolbar = new core::SchemeToolbar{ this };

    m_view    = new BoardView{ scene, this };

    toolbar->addAction ("misc/plus",  "", Qt::Key_ZoomIn,  this, &BoardDialog::zoomIn);
    toolbar->addAction ("misc/minus", "", Qt::Key_ZoomOut, this, &BoardDialog::zoomOut);
    toolbar->addSeparator ();
    toolbar->addAction ("misc/hand", "", this, &BoardDialog::togglePanning)->setCheckable (true);

    toolbar->setIconSize ({ 15, 15 });

    layout::gpio_t gpio;

    scene->addItem (new QGraphicsSvgItem{ ":/icons/common/boards/arduino-mega-2560.svg" });

    int ii = 0;

    for (const layout::pin_t pin : ARDUINO_MEGA_2560_PINS)
        {
        gpio.pin = pin;

        switch (ii % 3)
        {
        case 0:
            gpio.assignee = layout::Actuator{ NULL, "", layout::ICON_TURNOUT_LEFT, layout::actuatorMode::PULSE, 0, 0, 0, false };
            break;
        case 1:
            {
            gpio.assignee = layout::sensorPort{ layout::SensorModule{ NULL, { true, false, true, false }, "", 0, 0 },(uchar) (ii % 4) };
            break;
            }

        case 2:
            {
            gpio.assignee =layout::gpio_t::unused_v;
            break;
            }
        default:
            break;
        }

        scene->addItem (new PinLabel{ gpio });
        ++ii;
        }

    m_view->setViewport (new QOpenGLWidget{ this });
    m_view->scale (2.0, 2.0);

    addToolBar (Qt::TopToolBarArea, toolbar);

    setCentralWidget (m_view);
    setWindowIcon ("misc/microchip");
    setUnifiedTitleAndToolBarOnMac (true);
    setTitle ();
    }

void BoardDialog::zoomIn ()
    {
    m_view->scale (2.0, 2.0);
    }

void BoardDialog::zoomOut ()
    {
    m_view->scale (0.5, 0.5);
    }

void BoardDialog::togglePanning ()
    {
    QAction* action = static_cast<QAction*> (sender ());

    m_view->setDragMode (action->isChecked () ?
                         QGraphicsView::ScrollHandDrag :
                         QGraphicsView::NoDrag);
    }
void BoardDialog::setTitle ()
    {
    setWindowTitle (tr ("Board Viewer"));
    }
}
