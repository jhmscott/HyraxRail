/**
 * @file        common/zoomview.hpp
 * @brief       A graphics view that supports zooming via mouse wheels and gestures
 * @author      Justin Scott
 * @date        2026-12-05
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#pragma once

#include <QGraphicsView>

namespace ui::common
{

//////////////////////////////////////////////////////////////////////////////
/// A graphics view that supports zooming via mouse wheels and gestures
///
//////////////////////////////////////////////////////////////////////////////
class ZoomView : public QGraphicsView
    {
public:
    using QGraphicsView::QGraphicsView;

protected:
    //////////////////////////////////////////////////////////////////////////////
    /// Process a mouse wheel event
    ///
    /// @param[in]  event       Wheel event
    ///
    //////////////////////////////////////////////////////////////////////////////
    virtual void wheelEvent (QWheelEvent* event) override;

    //////////////////////////////////////////////////////////////////////////////
    /// Process a miscellaneous event
    ///
    /// @param[in]  event       Widget event
    ///
    //////////////////////////////////////////////////////////////////////////////
    virtual bool event (QEvent* event) override;
    };
} // namespace ui::common
