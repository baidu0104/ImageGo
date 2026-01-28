#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QToolBar>
#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>
#include <QLabel>
#include <QStatusBar>
#include <QHBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_canvas(new ImageCanvas(this))
{
    // We can use ui->setupUi(this) if we updated the .ui to QMainWindow, 
    // but we can also just ignore it for the central widget part.
    // However, cleanups is good. For now let's just use manual setup.
    // ui->setupUi(this); 

    setCentralWidget(m_canvas);
    resize(1024, 768);
    setWindowTitle("ImageGo - 图片处理工坊");

    createActions();
    createStatusBar();

    connect(m_canvas, &ImageCanvas::imageChanged, this, &MainWindow::onImageChanged);
    connect(m_canvas, &ImageCanvas::zoomChanged, this, &MainWindow::onZoomChanged);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::createActions()
{
    QToolBar *toolbar = addToolBar("工具栏");
    toolbar->setMovable(false);

    QAction *actOpen = toolbar->addAction("打开图片");
    actOpen->setShortcut(QKeySequence::Open);
    connect(actOpen, &QAction::triggered, this, &MainWindow::onOpen);

    QAction *actSave = toolbar->addAction("另存为");
    actSave->setShortcut(QKeySequence::Save);
    connect(actSave, &QAction::triggered, this, &MainWindow::onSaveAs);

    toolbar->addSeparator();

    QAction *actResize = toolbar->addAction("调整大小");
    connect(actResize, &QAction::triggered, this, &MainWindow::onResizeImage);

    m_actCrop = toolbar->addAction("裁剪模式");
    m_actCrop->setCheckable(true);
    connect(m_actCrop, &QAction::triggered, this, &MainWindow::onCropToggle);

    toolbar->addSeparator();
    
    QAction *actZoomIn = toolbar->addAction("放大");
    connect(actZoomIn, &QAction::triggered, m_canvas, &ImageCanvas::zoomIn);
    
    QAction *actZoomOut = toolbar->addAction("缩小");
    connect(actZoomOut, &QAction::triggered, m_canvas, &ImageCanvas::zoomOut);
    
    QAction *actReset = toolbar->addAction("1:1");
    connect(actReset, &QAction::triggered, m_canvas, &ImageCanvas::zoomReset);
}

void MainWindow::createStatusBar()
{
    m_statusLabel = new QLabel("就绪", this);
    statusBar()->addWidget(m_statusLabel);
}

void MainWindow::onOpen()
{
    QString fileName = QFileDialog::getOpenFileName(this, "打开图片", "", "图片文件 (*.png *.jpg *.jpeg *.bmp *.tiff)");
    if (!fileName.isEmpty()) {
        QImage img(fileName);
        if (img.isNull()) {
            QMessageBox::warning(this, "错误", "无法加载图片。");
            return;
        }
        // Ensure format with alpha for transparency
        if (img.format() != QImage::Format_ARGB32 && img.format() != QImage::Format_ARGB32_Premultiplied) {
            img = img.convertToFormat(QImage::Format_ARGB32);
        }
        m_canvas->setImage(img);
        m_actCrop->setChecked(false);
        m_canvas->endCrop(false);
        
        // Reset zoom
        m_canvas->zoomReset();
    }
}

void MainWindow::onSaveAs()
{
    QImage img;
    if (m_canvas->isCropping()) {
        img = m_canvas->getCroppedImage();
    } else {
        img = m_canvas->currentImage();
    }

    if (img.isNull()) return;

    QString fileName = QFileDialog::getSaveFileName(this, "保存图片", "", "PNG 图像 (*.png);;JPEG 图像 (*.jpg);;BMP 图像 (*.bmp)");
    if (!fileName.isEmpty()) {
        if (!img.save(fileName)) {
            QMessageBox::warning(this, "错误", "无法保存图片。");
        }
    }
}

void MainWindow::onResizeImage()
{
    const QImage &img = m_canvas->currentImage();
    if (img.isNull()) return;

    bool ok;
    int w = QInputDialog::getInt(this, "调整大小", "新宽度:", img.width(), 1, 10000, 1, &ok);
    if (ok) {
        // Simple aspect ratio preserve calc
        int h = (int)((double)w / img.width() * img.height());
        
        // Use SmoothTransformation for high quality
        QImage newImg = img.scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        m_canvas->setImage(newImg);
        
        // If cropping was active, reset it
        if (m_actCrop->isChecked()) {
             m_actCrop->setChecked(false);
             m_canvas->endCrop(false);
        }
    }
}

void MainWindow::onCropToggle()
{
    if (m_canvas->currentImage().isNull()) {
        m_actCrop->setChecked(false);
        return;
    }

    if (m_actCrop->isChecked()) {
        m_canvas->startCrop();
        m_statusLabel->setText("调整选框后再次点击“裁剪”按钮以确认应用。");
    } else {
        // Dialog to confirm? Or just apply?
        // Let's ask user or just apply. 
        // Typically toggle off implies "Done" or "Cancel".
        // Let's assume Done/Apply.
        
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "应用裁剪", "确认裁剪选中区域吗?",
                                      QMessageBox::Yes|QMessageBox::No|QMessageBox::Cancel);
        
        if (reply == QMessageBox::Yes) {
            m_canvas->endCrop(true);
        } else if (reply == QMessageBox::No) {
             m_canvas->endCrop(false);
        } else {
            // Cancel means re-enable toggle
            m_actCrop->setChecked(true);
            return; 
        }
    }
}

void MainWindow::onZoomChanged(double scale)
{
    m_statusLabel->setText(QString("缩放: %1%").arg(int(scale * 100)));
}

void MainWindow::onImageChanged(const QImage &image)
{
    if (image.isNull()) {
        m_statusLabel->setText("无图片");
    } else {
        m_statusLabel->setText(QString("尺寸: %1x%2").arg(image.width()).arg(image.height()));
    }
}
