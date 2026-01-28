#ifndef IMAGECANVAS_H
#define IMAGECANVAS_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include "cropitem.h"

class ImageCanvas : public QGraphicsView
{
    Q_OBJECT
public:
    explicit ImageCanvas(QWidget *parent = nullptr);

    void setImage(const QImage &image);
    const QImage& currentImage() const { return m_currentImage; }

    void startCrop();
    void endCrop(bool apply); // apply=true to crop, false to cancel
    bool isCropping() const;
    QImage getCroppedImage() const;
    void rotate(qreal angle);

    // Zooming
    void zoomOut();
    void zoomIn();
    void zoomReset();

protected:
    void wheelEvent(QWheelEvent *event) override;

signals:
    void imageChanged(const QImage &image);
    void zoomChanged(double scale);

private:
    QGraphicsScene *m_scene;
    QGraphicsPixmapItem *m_pixmapItem;
    CropItem *m_cropItem;
    QImage m_currentImage;

    void updateScene();
};

#endif // IMAGECANVAS_H
