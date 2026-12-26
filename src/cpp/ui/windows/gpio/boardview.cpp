/**
 * @file        gpio/boardview.cpp
 * @brief       Graphics view for the board viewer
 * @author      Justin Scott
 * @date        2026-12-04
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <ui/windows/gpio/boardview.hpp>
#include <ui/windows/gpio/utils.hpp>

#include <QPainterStateGuard>
#include <QStyleHints>

namespace ui::gpio
{

///////////////////////////////////////////////////////////////////////////////
/// Removes any scale from a painter and the view rect
///
/// @param[in,out]  painter     Painter to remove scale from
/// @param[in,out]  rect        Rect to remove scale from
///
///////////////////////////////////////////////////////////////////////////////
static void descalePainter (QPainter& painter, QRectF& rect)
    {
    QTransform transform = painter.transform ();

    qreal sx = std::hypot (transform.m11(), transform.m12());
    qreal sy = std::hypot (transform.m21 (), transform.m22 ());

    painter.scale (1.0 / sx, 1.0 / sy);

    rect = QRectF{ rect.x () * sx,
                   rect.y () * sy,
                   rect.width () * sx,
                   rect.height ()* sy };
    }

BoardView::BoardView (QGraphicsScene* scene, QWidget* parent) :
    core::ZoomView (scene, parent)
    {
    setLegendText ();
    }

void BoardView::drawForeground (QPainter* painter, const QRectF& rectBase)
    {
    static constexpr qreal MARGIN = 15.0;
    static constexpr qreal RADIUS = 5.0;

    Q_CHECK_PTR (painter);

    QPainterStateGuard  grd{ painter };
    QRectF              rect = rectBase;

    descalePainter (*painter, rect);

    const bool isDarkMode = Qt::ColorScheme::Dark == qApp->styleHints ()->colorScheme ();

    painter->setRenderHints (QPainter::Antialiasing);

    QPointF dotpos = rect.bottomLeft ();

    dotpos.rx () += MARGIN;
    dotpos.ry () -= MARGIN;

    for (size_t ii = 0; ii < std::size (PIN_COLORS); ++ii)
        {
        painter->setPen (Qt::NoPen);

        // Shadow
        painter->setBrush (isDarkMode ? Qt::lightGray : Qt::gray);
        painter->drawEllipse ({ dotpos.x () + 1, dotpos.y () + 1 }, RADIUS, RADIUS);

        // Main dot
        painter->setBrush (PIN_COLORS[ii]);
        painter->drawEllipse (dotpos, RADIUS, RADIUS);

        // Legend label
        QRectF textRec{ dotpos, QSizeF{ rect.width (), RADIUS * 2 } };

        textRec.setX (textRec.x () + 2 * RADIUS);
        textRec.setY (textRec.y () - 2 * RADIUS);
        textRec.setWidth (textRec.width () - (RADIUS + 2 * MARGIN));

        painter->setPen (isDarkMode ? Qt::white : Qt::black);
        painter->drawText (textRec, m_legendText[ii], Qt::AlignLeft | Qt::AlignVCenter);

        dotpos.ry () -= MARGIN + RADIUS;
        }
    }

void BoardView::setLegendText ()
    {
    m_legendText[0] = tr ("Actuator");
    m_legendText[1] = tr ("Sensor");
    m_legendText[2] = tr ("Reserved");
    m_legendText[3] = tr ("Unused");
    }

} // namespace ui::gpio
