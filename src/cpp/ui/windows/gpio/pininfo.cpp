/**
 * @file        gpio/pininfo.cpp
 * @brief       Extended pin information
 * @author      Justin Scott
 * @date        2026-12-06
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <ui/app/actuators/actuatorbutton.hpp>

#include <ui/windows/gpio/actuatorbutton.hpp>
#include <ui/windows/gpio/pininfo.hpp>
#include <ui/windows/gpio/utils.hpp>

#include <ui/app/sensors/sensorstate.hpp>

#include <QGraphicsTextItem>
#include <QGraphicsProxyWidget>

namespace ui::gpio
{

PinInfo::PinInfo (const layout::gpio_t& gpio, QGraphicsItem* parent) :
    QGraphicsObject (parent),
    m_gpio (gpio)
    {
    QSizeF size;

    m_text = new QGraphicsTextItem{ this };

    m_text->setDefaultTextColor (Qt::black);

    switch (m_gpio.getAssignment ())
        {
        case layout::PIN_SENSOR:
            {
            auto& [sensor, port] = std::get<layout::sensorPort> (m_gpio.assignee);

            auto* widget = new QGraphicsProxyWidget{ this };
            widget->setWidget (new sensors::SensorDisplayState{ sensor, port, 10, NULL });

            QPalette pal = widget->palette ();

            pal.setBrush (QPalette::Window, PIN_COLORS[m_gpio.getAssignment ()]);

            widget->setAutoFillBackground (true);
            widget->setPalette (pal);

            m_widget    = widget;
            size        = m_widget->boundingRect ().size ();
            break;
            }

        case layout::PIN_ACTUATOR:
            {
            auto& actuator = std::get<layout::Actuator> (m_gpio.assignee);

            auto* widget = new ActuatorButton{ actuator, this };

            size     = widget->getSize ();
            m_widget = widget;
            break;
            }
        default:
            break;
        }

    if (NULL != m_widget)
        {
        m_widget->setPos (boundingRect ().center ().x () -
                          size.width () / 2,
                          boundingRect ().bottom () -
                          size.height ());
        }

    setText ();
    }

void PinInfo::setText ()
    {
    m_text->setPlainText (m_gpio.pin.name + "\n\n" + layout::formatCapabilities (m_gpio.pin.capabilities));
    }

} // namespace ui::gpio
