/**
 * @file        gpio/boardview.hpp
 * @brief       Graphics view for the board viewer
 * @author      Justin Scott
 * @date        2026-12-04
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#pragma once

#include <common.hpp>

#include <ui/lang.hpp>

#include <ui/common/zoomview.hpp>

#include <layout/gpio.hpp>

#include <QGraphicsView>

namespace ui::gpio
{

///////////////////////////////////////////////////////////////////////////////
/// Graphics view for the board viewer
///
///////////////////////////////////////////////////////////////////////////////
class BoardView : public common::ZoomView
    {
    Q_OBJECT
public:
    ///////////////////////////////////////////////////////////////////////////////
    /// Constructor
    ///
    /// @param[in]  scene       Graphics scene
    /// @param[in]  parent      Parent widget
    ///
    ///////////////////////////////////////////////////////////////////////////////
    BoardView (QGraphicsScene* scene, QWidget* parent);

protected:
    ///////////////////////////////////////////////////////////////////////////////
    /// Draws the legend on the foreground of the view
    ///
    /// @param[in]  painter     Painter to paint the foreground with
    /// @param[in]  rect        View rect
    ///
    ///////////////////////////////////////////////////////////////////////////////
    virtual void drawForeground (QPainter* painter, const QRectF& rect) override;

private:
    std::array<QString, layout::NUM_PIN_ASSIGNMENTS> m_legendText;  ///< Text labels for legend

    UILANG_ON_CHANGE (QGraphicsView, setLegendText (); update ();)

    ///////////////////////////////////////////////////////////////////////////////
    /// Set the label strings for the legend
    ///
    ///////////////////////////////////////////////////////////////////////////////
    void setLegendText ();
    };

} // namespace ui::gpio
