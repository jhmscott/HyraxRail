/**
 * @file        gpio/pininfo.hpp
 * @brief       Extended pin information
 * @author      Justin Scott
 * @date        2026-12-06
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#pragma once

#include <layout/gpio.hpp>

#include <ui/lang.hpp>

#include <QGraphicsItem>

namespace ui::gpio
{

///////////////////////////////////////////////////////////////////////////////
/// Extended pin information
///
///////////////////////////////////////////////////////////////////////////////
class PinInfo : public QGraphicsObject
    {
public:
    ///////////////////////////////////////////////////////////////////////////////
    /// Constructor
    ///
    /// @param[in]  gpio        Pin to display info for
    /// @param[in]  parent      Parent item
    ///
    ///////////////////////////////////////////////////////////////////////////////
    explicit PinInfo (const layout::gpio_t& gpio, QGraphicsItem* parent = NULL);

    ///////////////////////////////////////////////////////////////////////////////
    /// Get the item's bounding rect
    ///
    /// @return     Bounding rect
    ///
    ///////////////////////////////////////////////////////////////////////////////
    QRectF boundingRect () const override { return { 0, 0, 200, 160 }; }

private:
    layout::gpio_t            m_gpio;         ///< Pin we are displaying info for
    QGraphicsTextItem*      m_text;         ///< Information text
    QGraphicsObject*        m_widget = NULL;///< Component widget

    UILANG_GRAPHICS_ON_CHANGE (QGraphicsObject, setText ())

    //////////////////////////////////////////////////////////////////////////////
    /// Set the information text
    ///
    //////////////////////////////////////////////////////////////////////////////
    void setText ();

    ///////////////////////////////////////////////////////////////////////////////
    /// Paint the item. Default implementation that just paints children
    ///
    ///////////////////////////////////////////////////////////////////////////////
    void paint (QPainter*, const QStyleOptionGraphicsItem*, QWidget*) override {};
    };

} // namespace ui::gpio
