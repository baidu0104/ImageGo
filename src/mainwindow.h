#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "canvas/imagecanvas.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onOpen();
    void onSaveAs();
    void onResizeImage();
    void onCropToggle();
    void onZoomChanged(double scale);
    void onImageChanged(const QImage &image);

private:
    Ui::MainWindow *ui;
    ImageCanvas *m_canvas;
    QLabel *m_statusLabel;
    
    QAction *m_actCrop;
    
    void createActions();
    void createStatusBar();
};
#endif // MAINWINDOW_H
