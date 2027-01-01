/**
 * @file        core/graphicsbtn.cpp
 * @brief       Graphics item that behaves like an SVG based toggle push button
 * @author      Justin Scott
 * @date        2026-12-28
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <ui/core/graphicsbtn.hpp>

#include <QGraphicsSceneMouseEvent>
#include <QSvgRenderer>

namespace ui::core
{

///////////////////////////////////////////////////////////////////////////////
/// Get the path to the button based on the state
///
/// @param[in]  icon        Icon paths
/// @param[in]  state       Button state
///
/// @return     Path for button's icon
///
///////////////////////////////////////////////////////////////////////////////
static QString getPath (const utils::resources::Icon::paths& icon, bool state)
    {
    if (state)
        {
        return icon.on.value_or (icon.def.value_or (""));
        }
    else
        {
        return icon.off.value_or (icon.def.value_or (""));
        }
    }

GraphicsButton::GraphicsButton (utils::resources::Icon::paths   icon,
                                QGraphicsItem*                  parent) :
    QGraphicsSvgItem (getPath (icon, false), parent),
    m_icon (std::move (icon))
    {
    setCursor (Qt::PointingHandCursor);
    }

void GraphicsButton::setState (bool state)
    {
    m_state = state;

    renderer ()->load (getPath (m_icon, m_state));
    update ();
    }

void GraphicsButton::setIcon (utils::resources::Icon::paths icon)
    {
    m_icon = std::move (icon);

    renderer ()->load (getPath (m_icon, m_state));
    update ();
    }

void GraphicsButton::setSize (const QSizeF& size)
    {
    QSizeF currentSize = boundingRect ().size ();

    // Use the smaller ratio so it fits completely inside targetSize
    qreal scaleFactor = qMin (size.width () / currentSize.width (),
                              size.height () / currentSize.height ());
    setScale (scaleFactor);
    m_size = size;
    }

void GraphicsButton::mousePressEvent (QGraphicsSceneMouseEvent* event)
    {
    if (Qt::LeftButton == event->button ())
        {
        m_pressed = true;
        update ();
        event->accept ();
        }
    }

void GraphicsButton::mouseReleaseEvent (QGraphicsSceneMouseEvent* event)
    {
    if (m_pressed && Qt::LeftButton == event->button ())
        {
        m_pressed = false;

        if (boundingRect ().contains (event->pos ()))
            {
            setState (not m_state);
            emit clicked (m_state);
            }
        else
            {
            update ();
            }
        }
    }

} // namespace ui::core
