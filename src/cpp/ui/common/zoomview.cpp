/**
 * @file        common/zoomview.cpp
 * @brief       A graphics view that supports zooming via mouse wheels and gestures
 * @author      Justin Scott
 * @date        2026-12-05
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <ui/common/zoomview.hpp>

#include <QWheelEvent>
#include <QtDebug>

namespace ui::common
{
void ZoomView::wheelEvent (QWheelEvent* event)
    {
    Q_CHECK_PTR (event);

    if (event->modifiers () == Qt::ControlModifier &&
                          0 != event->angleDelta ().y ())
        {
        static constexpr qreal FACTOR = 0.001;

        const qreal toScale = 1.0 + FACTOR * abs (event->angleDelta ().y ());

        if (event->angleDelta ().y () > 0)
            {
            scale (toScale, toScale);
            }
        else
            {
            scale (1.0 / toScale, 1.0 /toScale);
            }

        event->accept();
        }
    else
        {
        QGraphicsView::wheelEvent (event);
        }
    }

bool ZoomView::event (QEvent* event)
    {
    bool rc = false;

    Q_CHECK_PTR (event);

    switch (event->type ())
        {
        case QEvent::NativeGesture:
            {
            QNativeGestureEvent* gesture = static_cast<QNativeGestureEvent*> (event);

            switch (gesture->gestureType ())
                {
                case Qt::ZoomNativeGesture:
                case Qt::SmartZoomNativeGesture:
                    {
                    const qreal toScale = 1.0 + gesture->value ();

                    scale (toScale, toScale);
                    break;
                    }
                default:
                    {
                    break;
                    }
                }

            event->accept ();
            break;
            }
        default:
            {
            rc = QGraphicsView::event (event);
            break;
            }
        }

    return rc;
    }


}
