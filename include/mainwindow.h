// #ifndef MAINWINDOW_H
// #define MAINWINDOW_H

// #include <QMainWindow>   // Подключение базового класса QMainWindow
// //#include "ui_mainwindow.h"  // Подключение сгенерированного UI-файла


// #include "CameraGUI.h"


// namespace Ui {
// class MainWindow;
// }

// class MainWindow : public QMainWindow {
//     Q_OBJECT

// public:
//     explicit MainWindow(QWidget *parent = nullptr);  // Конструктор
//     ~MainWindow();  // Деструктор

// protected:
//     void enterEvent(QEvent *event) override;  // Переопределение enterEvent для обновления списка

//    private slots:
//     void onConnectButtonClicked();
//     void onDisconnectButtonClicked();
//     void updateCameraList();
   



// private:
//     Ui::MainWindow *ui;  // Указатель на UI
//     CameraGUI *camera;  // Указатель на объект камеры

// };

// #endif // MAINWINDOW_H
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "CameraGUI.h"  // Подключаем класс для работы с камерой

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);  // Конструктор
    ~MainWindow();  // Деструктор
    void saveImageToResources(const cv::Mat& image, const std::string& filename) ;


private slots:
    void updateCameraList();  // Слот для обновления списка камер
    void onConnectButtonClicked();  // Слот для подключения камеры
    void onDisconnectButtonClicked();  // Слот для отключения камеры
        void onCaptureButtonClicked();  // Слот для захвата фотографии

private:
    Ui::MainWindow *ui;  // Интерфейс пользователя
    CameraGUI *camera;  // Объект для управления камерой
};

#endif // MAINWINDOW_H
