#include "cropitem.h"
#include <QPainter>
#include <QGraphicsSceneMouseEvent>
#include <QCursor>
#include <QDebug>

CropItem::CropItem(QGraphicsItem *parent)
    : QGraphicsObject(parent),
      m_rect(0, 0, 100, 100),
      m_currentHandle(None),
      m_handleSize(10.0)
{
    setFlags(ItemIsSelectable | ItemIsMovable | ItemSendsGeometryChanges);
    setAcceptHoverEvents(true);
}

QRectF CropItem::boundingRect() const
{
    // Include the handles in the bounding rect
    return m_rect.adjusted(-m_handleSize, -m_handleSize, m_handleSize, m_handleSize);
}

void CropItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    // Draw the crop rectangle area (transparent outside, or dashed line)
    QPen pen(Qt::white);
    pen.setStyle(Qt::DashLine);
    pen.setWidth(1);
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);
    painter->drawRect(m_rect);
    
    pen.setColor(Qt::black);
    pen.setDashOffset(5);
    painter->setPen(pen);
    painter->drawRect(m_rect);

    // Draw handles
    painter->setPen(Qt::black);
    painter->setBrush(Qt::white);

    // Corner handles
    painter->drawRect(handleRect(TopLeft));
    painter->drawRect(handleRect(TopRight));
    painter->drawRect(handleRect(BottomLeft));
    painter->drawRect(handleRect(BottomRight));

    // Side handles
    painter->drawRect(handleRect(Top));
    painter->drawRect(handleRect(Bottom));
    painter->drawRect(handleRect(Left));
    painter->drawRect(handleRect(Right));
}

void CropItem::setRect(const QRectF &rect)
{
    if (m_rect == rect) return;
    prepareGeometryChange();
    m_rect = rect;
    update();
}

void CropItem::setLimitRect(const QRectF &limit)
{
    m_limitRect = limit;
}

CropItem::Handle CropItem::handleAt(const QPointF &pos) const
{
    if (handleRect(TopLeft).contains(pos)) return TopLeft;
    if (handleRect(TopRight).contains(pos)) return TopRight;
    if (handleRect(BottomLeft).contains(pos)) return BottomLeft;
    if (handleRect(BottomRight).contains(pos)) return BottomRight;
    if (handleRect(Top).contains(pos)) return Top;
    if (handleRect(Bottom).contains(pos)) return Bottom;
    if (handleRect(Left).contains(pos)) return Left;
    if (handleRect(Right).contains(pos)) return Right;
    
    if (m_rect.contains(pos)) return Move;

    return None;
}

QRectF CropItem::handleRect(Handle handle) const
{
    QPointF center;
    switch (handle) {
        case TopLeft:     center = m_rect.topLeft(); break;
        case TopRight:    center = m_rect.topRight(); break;
        case BottomLeft:  center = m_rect.bottomLeft(); break;
        case BottomRight: center = m_rect.bottomRight(); break;
        case Top:         center = QPointF(m_rect.center().x(), m_rect.top()); break;
        case Bottom:      center = QPointF(m_rect.center().x(), m_rect.bottom()); break;
        case Left:        center = QPointF(m_rect.left(), m_rect.center().y()); break;
        case Right:       center = QPointF(m_rect.right(), m_rect.center().y()); break;
        default: return QRectF();
    }
    return QRectF(center.x() - m_handleSize/2, center.y() - m_handleSize/2, m_handleSize, m_handleSize);
}

void CropItem::setCursorShape(Handle handle)
{
    switch (handle) {
        case TopLeft:
        case BottomRight: setCursor(Qt::SizeFDiagCursor); break;
        case TopRight:
        case BottomLeft:  setCursor(Qt::SizeBDiagCursor); break;
        case Top:
        case Bottom:      setCursor(Qt::SizeVerCursor); break;
        case Left:
        case Right:       setCursor(Qt::SizeHorCursor); break;
        case Move:        setCursor(Qt::SizeAllCursor); break;
        default:          setCursor(Qt::ArrowCursor); break;
    }
}

void CropItem::hoverMoveEvent(QGraphicsSceneHoverEvent *event)
{
    Handle handle = handleAt(event->pos());
    setCursorShape(handle);
    QGraphicsObject::hoverMoveEvent(event);
}

void CropItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) return;
    
    m_currentHandle = handleAt(event->pos());
    if (m_currentHandle != None) {
        m_startPos = event->pos();
        m_startRect = m_rect;
    }
    QGraphicsObject::mousePressEvent(event);
}

void CropItem::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if (m_currentHandle == None) return;

    QPointF diff = event->pos() - m_startPos;
    QRectF newRect = m_startRect;

    switch (m_currentHandle) {
        case Move:
            newRect.translate(diff);
            break;
        case TopLeft:
            newRect.setTopLeft(newRect.topLeft() + diff);
            break;
        case TopRight:
            newRect.setTopRight(newRect.topRight() + diff);
            break;
        case BottomLeft:
            newRect.setBottomLeft(newRect.bottomLeft() + diff);
            break;
        case BottomRight:
            newRect.setBottomRight(newRect.bottomRight() + diff);
            break;
        case Top:
            newRect.setTop(newRect.top() + diff.y());
            break;
        case Bottom:
            newRect.setBottom(newRect.bottom() + diff.y());
            break;
        case Left:
            newRect.setLeft(newRect.left() + diff.x());
            break;
        case Right:
            newRect.setRight(newRect.right() + diff.x());
            break;
        default: break;
    }

    // Normalizing incase of negative width/height flipping
    if (newRect.width() < 0) {
        // Swap left controls if flipped? For simplicity, prevent flip or handle simply
        // Here we just re-normalize
        newRect = newRect.normalized();
    }
    if (newRect.height() < 0) {
        newRect = newRect.normalized();
    }

    // Limit check
    if (!m_limitRect.isNull()) {
        if (m_currentHandle == Move) {
            if (newRect.left() < m_limitRect.left()) newRect.moveLeft(m_limitRect.left());
            if (newRect.top() < m_limitRect.top()) newRect.moveTop(m_limitRect.top());
            if (newRect.right() > m_limitRect.right()) newRect.moveRight(m_limitRect.right());
            if (newRect.bottom() > m_limitRect.bottom()) newRect.moveBottom(m_limitRect.bottom());
        } else {
             // For resizing, clamp coordinates
             newRect = newRect.intersected(m_limitRect);
        }
    }

    setRect(newRect);
}

void CropItem::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    m_currentHandle = None;
    setCursor(Qt::ArrowCursor);
    QGraphicsObject::mouseReleaseEvent(event);
}
