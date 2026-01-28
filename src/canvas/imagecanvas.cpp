#include "imagecanvas.h"
#include <QWheelEvent>
#include <QScrollBar>
#include <cmath>

ImageCanvas::ImageCanvas(QWidget *parent)
    : QGraphicsView(parent),
      m_scene(new QGraphicsScene(this)),
      m_pixmapItem(nullptr),
      m_cropItem(nullptr)
{
    setScene(m_scene);
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);
    setDragMode(QGraphicsView::ScrollHandDrag);
    setBackgroundBrush(QBrush(QColor(40, 40, 40))); // Dark background
}

void ImageCanvas::setImage(const QImage &image)
{
    m_currentImage = image;
    updateScene();
    emit imageChanged(m_currentImage);
}

void ImageCanvas::updateScene()
{
    m_scene->clear();
    m_pixmapItem = m_scene->addPixmap(QPixmap::fromImage(m_currentImage));
    m_cropItem = nullptr; // Cleared by scene clear
    
    setSceneRect(m_pixmapItem->boundingRect());
}

void ImageCanvas::startCrop()
{
    if (isCropping() || m_currentImage.isNull()) return;

    // Disable drag mode to allow crop item interaction if needed, 
    // but CropItem handles its own events. 
    // However, View's drag mode consumes mouse events.
    setDragMode(QGraphicsView::NoDrag);

    m_cropItem = new CropItem();
    m_scene->addItem(m_cropItem);
    
    // Initial crop rect: 80% of image size, centered
    QRectF imgRect = m_pixmapItem->boundingRect();
    qreal w = imgRect.width() * 0.8;
    qreal h = imgRect.height() * 0.8;
    QRectF initialRect(
        (imgRect.width() - w) / 2,
        (imgRect.height() - h) / 2,
        w, h
    );
    
    m_cropItem->setRect(initialRect);
    m_cropItem->setLimitRect(imgRect);
    m_cropItem->setZValue(10); // On top
}

void ImageCanvas::endCrop(bool apply)
{
    if (!isCropping()) return;

    if (apply && m_cropItem) {
        QRectF cropRect = m_cropItem->rect();
        // Convert to integer rect for QImage copy
        // Ensure it's within bounds (CropItem handles this but double check)
        QRectF imgRect = m_pixmapItem->boundingRect();
        cropRect = cropRect.intersected(imgRect);
        
        QImage cropped = m_currentImage.copy(cropRect.toRect());
        setImage(cropped);
    }

    if (m_cropItem) {
        m_scene->removeItem(m_cropItem);
        delete m_cropItem;
        m_cropItem = nullptr;
    }

    setDragMode(QGraphicsView::ScrollHandDrag);
}

bool ImageCanvas::isCropping() const
{
    return m_cropItem != nullptr;
}

QImage ImageCanvas::getCroppedImage() const
{
    if (!isCropping() || !m_cropItem) return QImage();

    QRectF cropRect = m_cropItem->rect();
    // Convert to integer rect for QImage copy
    QRectF imgRect = m_pixmapItem->boundingRect();
    cropRect = cropRect.intersected(imgRect);
    
    return m_currentImage.copy(cropRect.toRect());
}

void ImageCanvas::rotate(qreal angle)
{
    // Not implemented yet given requirements, but stub provided
}

void ImageCanvas::wheelEvent(QWheelEvent *event)
{
    // Zoom logic
    if (event->modifiers() & Qt::ControlModifier) {
        const double scaleFactor = 1.15;
        if (event->angleDelta().y() > 0) {
            scale(scaleFactor, scaleFactor);
        } else {
            scale(1.0 / scaleFactor, 1.0 / scaleFactor);
        }
        event->accept();
        // Update status or emit signal
        emit zoomChanged(transform().m11());
    } else {
        QGraphicsView::wheelEvent(event);
    }
}

void ImageCanvas::zoomIn()
{
    scale(1.2, 1.2);
    emit zoomChanged(transform().m11());
}

void ImageCanvas::zoomOut()
{
    scale(1.0/1.2, 1.0/1.2);
    emit zoomChanged(transform().m11());
}

void ImageCanvas::zoomReset()
{
    resetTransform();
    emit zoomChanged(1.0);
}
