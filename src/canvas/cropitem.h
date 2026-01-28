#ifndef CROPITEM_H
#define CROPITEM_H

#include <QGraphicsObject>
#include <QBrush>
#include <QPen>

class CropItem : public QGraphicsObject
{
    Q_OBJECT
public:
    explicit CropItem(QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void setRect(const QRectF &rect);
    QRectF rect() const { return m_rect; }

    void setLimitRect(const QRectF &limit);

protected:
    void hoverMoveEvent(QGraphicsSceneHoverEvent *event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;

private:
    enum Handle {
        None, TopLeft, Top, TopRight, Right, BottomRight, Bottom, BottomLeft, Left, Move
    };

    QRectF m_rect;
    QRectF m_limitRect;
    Handle m_currentHandle;
    QPointF m_startPos;
    QRectF m_startRect;
    
    qreal m_handleSize;

    Handle handleAt(const QPointF &pos) const;
    void setCursorShape(Handle handle);
    QRectF handleRect(Handle handle) const;
};

#endif // CROPITEM_H
