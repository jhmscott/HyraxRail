/**
 * @file        gpio/pinlabel.hpp
 * @brief       Label for a GPIO pin on the board viewer
 * @author      Justin Scott
 * @date        2026-12-05
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#pragma once

#include <layout/gpio.hpp>

#include <ui/core/schemeicon.hpp>

#include <ui/windows/gpio/pininfo.hpp>

#include <QGraphicsItem>
#include <QPropertyAnimation>
#include <QGraphicsTextItem>

namespace ui::gpio
{

///////////////////////////////////////////////////////////////////////////////
/// Label for a GPIO pin on the board viewer
///
///////////////////////////////////////////////////////////////////////////////
class PinLabel : public QGraphicsObject
    {
    Q_OBJECT

    Q_PROPERTY (QRectF rect READ boundingRect WRITE setRect);
public:
    ///////////////////////////////////////////////////////////////////////////////
    /// Constructor
    ///
    /// @param[in]  gpio    Pin to create label for
    ///
    ///////////////////////////////////////////////////////////////////////////////
    explicit PinLabel (layout::gpio_t gpio);

    ///////////////////////////////////////////////////////////////////////////////
    /// Get the label's bounding rect
    ///
    ///////////////////////////////////////////////////////////////////////////////
    QRectF boundingRect () const override { return m_rect; }

protected:
    ///////////////////////////////////////////////////////////////////////////////
    /// Handle the mouse hovering over this item
    ///
    /// @param[in]  event       Hover event
    ///
    ///////////////////////////////////////////////////////////////////////////////
    virtual void hoverEnterEvent (QGraphicsSceneHoverEvent* event) override;

    ///////////////////////////////////////////////////////////////////////////////
    /// Handle the mouse stopping hovering over this item
    ///
    /// @param[in]  event       Hover event
    ///
    ///////////////////////////////////////////////////////////////////////////////
    virtual void hoverLeaveEvent (QGraphicsSceneHoverEvent* event) override;

private:
    layout::gpio_t                m_gpio;             ///< GPIO pin information
    QRectF                      m_rect;             ///< Item rect
    QGraphicsPolygonItem*       m_background;       ///< Label background
    QGraphicsLineItem*          m_line;             ///< Line from pin to label
    QPropertyAnimation*         m_anim;             ///< Label expansion animation
    QGraphicsTextItem*          m_text;             ///< Pin label
    PinInfo*                    m_info;             ///< Expanded pin information
    core::SchemeGraphicsButton* m_pinBtn;           ///< Button to pin to the expanded state
    bool                        m_expanded = false; ///< True if pin is expanded

    ///////////////////////////////////////////////////////////////////////////////
    /// Paint the item. Default implementation that just paints children
    ///
    ///////////////////////////////////////////////////////////////////////////////
    void paint (QPainter*, const QStyleOptionGraphicsItem*, QWidget*) override {}

    ///////////////////////////////////////////////////////////////////////////////
    /// Set the label bounding rect
    ///
    /// @param[in]  rect        New bounding rect
    ///
    ///////////////////////////////////////////////////////////////////////////////
    void setRect (const QRectF& rect);

private slots:
    ///////////////////////////////////////////////////////////////////////////////
    /// Handle the change to the color scheme
    ///
    /// @param[in]  scheme      New color scheme
    ///
    ///////////////////////////////////////////////////////////////////////////////
    void colorSchemeChanged (Qt::ColorScheme scheme);

    ///////////////////////////////////////////////////////////////////////////////
    /// Called when the animation completes
    ///
    ///////////////////////////////////////////////////////////////////////////////
    void animationComplete ();
    };
}
