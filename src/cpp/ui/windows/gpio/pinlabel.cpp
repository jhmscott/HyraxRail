/**
 * @file        gpio/pinlabel.cpp
 * @brief       Label for a GPIO pin on the board viewer
 * @author      Justin Scott
 * @date        2026-12-05
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <ui/app/actuators/actuatorbutton.hpp>

#include <ui/windows/gpio/pinlabel.hpp>
#include <ui/windows/gpio/utils.hpp>

#include <QApplication>
#include <QStyleHints>
#include <QGraphicsLineItem>
#include <QGraphicsPolygonItem>
#include <QGraphicsProxyWidget>
#include <QGraphicsTextItem>
#include <QPropertyAnimation>

namespace ui::gpio
{

static constexpr QRectF LABEL_RECT{ -100, -7.5, 100, 15 };
static constexpr QRectF EXPANDED_RECT{ -200, -100, 200, 200 };

static constexpr int  ANIMATION_TIME = 100; ///< time to animtate in ms

PinLabel::PinLabel (layout::gpio_t gpio) :
    m_gpio (std::move (gpio))
    {
    const bool isDarkMode = Qt::ColorScheme::Dark == qApp->styleHints ()->colorScheme ();

    m_anim       = new QPropertyAnimation{ this, "rect", this };

    m_background = new QGraphicsPolygonItem{ this };

    m_background->setBrush (PIN_COLORS[m_gpio.getAssignment ()]);
    m_background->setPen (QPen{ isDarkMode ? Qt::white : Qt::black, 1 });

    setRect (LABEL_RECT);

    m_line = new QGraphicsLineItem{ this };

    m_line->setLine (0, 0, -25, 0);
    m_line->setPen (QPen{ isDarkMode ? Qt::white : Qt::black, 2 });

    m_text = new QGraphicsTextItem{ m_gpio.pin.name, this };

    m_text->setPos (-80, -10);
    m_text->setDefaultTextColor (Qt::black);

    m_info = new PinInfo{ m_gpio, this };

    m_info->setFlag (QGraphicsItem::ItemIgnoresTransformations, true);
    m_info->hide ();

    m_pinBtn = new core::SchemeGraphicsButton{ "misc/push-pin", this };

    m_pinBtn->setFlag (QGraphicsItem::ItemIgnoresTransformations, true);
    m_pinBtn->hide ();

    QPoint pt = m_gpio.pin.pos;

    switch (m_gpio.pin.dir)
        {
        case layout::cardinalDirection::NORTH:
            {
            setRotation (90.0);

            m_info->setRotation (360.0 - 90.0);
            m_info->setPos (EXPANDED_RECT.left (), -EXPANDED_RECT.top ());

            m_pinBtn->setPos (EXPANDED_RECT.left () + 10, EXPANDED_RECT.top () + 40);
            m_pinBtn->setRotation (360.0 - 90.0);

            break;
            }
        case layout::cardinalDirection::EAST:
            {
            setRotation (180.0);
            m_info->setRotation (360.0 - 180.0);
            m_pinBtn->setRotation (360.0 - 180.0);
            break;
            }
        case layout::cardinalDirection::SOUTH:
            {
            setRotation (270.0);
            m_info->setRotation (360.0 - 270.0);
            m_pinBtn->setRotation (360.0 - 270.0);
            break;
            }
        case layout::cardinalDirection::WEST:
            {
            m_info->setPos (EXPANDED_RECT.topLeft ());
            // Default orientation
            break;
            }
        }

    setPos (pt);
    setFlag (QGraphicsItem::ItemIgnoresTransformations, true);
    setAcceptHoverEvents (true);

    connect (qApp->styleHints (),
            &QStyleHints::colorSchemeChanged,
             this,
            &PinLabel::colorSchemeChanged);

    connect (m_anim,
            &QPropertyAnimation::finished,
             this,
            &PinLabel::animationComplete);
    }

void PinLabel::hoverEnterEvent (QGraphicsSceneHoverEvent* event)
    {
    if (not m_expanded)
        {
        m_expanded = true;

        setZValue (1.0);

        m_info->hide ();
        m_text->hide ();
        m_pinBtn->hide ();

        m_anim->stop ();

        m_anim->setStartValue (m_rect);
        m_anim->setEndValue (EXPANDED_RECT);
        m_anim->setDuration (ANIMATION_TIME);
        m_anim->start ();
        }
    }

void PinLabel::hoverLeaveEvent (QGraphicsSceneHoverEvent* event)
    {
    if (not m_pinBtn->getState ())
        {
        m_expanded = false;

        setZValue (0.0);

        m_info->hide ();
        m_text->hide ();
        m_pinBtn->hide ();

        m_anim->stop ();

        m_anim->setStartValue (m_rect);
        m_anim->setEndValue (LABEL_RECT);
        m_anim->setDuration (ANIMATION_TIME);
        m_anim->start ();
        }
    }

void PinLabel::setRect (const QRectF& rect)
    {
    m_rect = rect;
    m_background->setPolygon (
        QPolygonF
        {
            m_rect.topLeft (),
            m_rect.bottomLeft (),
            { -40.0,    m_rect.bottom () },
            { -25.0,    0.0 },
            { -40.0,    m_rect.top () },
        });

    prepareGeometryChange ();
    }

void PinLabel::animationComplete ()
    {
    if (m_expanded)
        {
        m_info->show ();
        m_pinBtn->show ();
        }
    else
        {
        m_text->show ();
        }
    }

void PinLabel::colorSchemeChanged (Qt::ColorScheme scheme)
    {
    Q_ASSERT (Qt::ColorScheme::Unknown != scheme);

    const bool isDarkMode = Qt::ColorScheme::Dark == scheme;

    m_line->setPen (QPen{ isDarkMode ? Qt::white : Qt::black, 2 });
    m_background->setPen (QPen{ isDarkMode ? Qt::white : Qt::black, 1 });
    }
}
