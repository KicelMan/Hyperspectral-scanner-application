#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "CameraGUI.h"
#include "logger.h"  // Включаем логгер
#include <thread>


namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onCaptureButtonClicked();
    void onConnectButtonClicked();
    void onDisconnectButtonClicked();
    void updateCameraList();

private:
    Ui::MainWindow* ui;
    CameraGUI cameraGUI;
    QImage matToQImage(const cv::Mat& mat);  // Прототип метода преобразования
    QPixmap MatToPixmap(cv::Mat src);
    void updateLabelWithImage(const cv::Mat& mat);
};

#endif // MAINWINDOW_H
