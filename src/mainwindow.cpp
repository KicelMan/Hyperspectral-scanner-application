// // // #include "mainwindow.h"
// // // #include <QMessageBox>
// // // #include <pylon/PylonIncludes.h>
// // // #include <opencv2/opencv.hpp>
// // // MainWindow::MainWindow(QWidget *parent)
// // //     : QMainWindow(parent), ui(new Ui::MainWindow) {
// // //     ui->setupUi(this);  // Инициализация интерфейса

// // //     // Привязка сигнала нажатия кнопки к нашему слоту ОБРАЗЕЦ
// // // //   connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::on_pushButton_clicked);


// // //   // Пример подключения камеры и захвата изображения
// // //     try {
// // //         PylonInitialize();  // Инициализация Pylon

// // //         CInstantCamera camera(CTlFactory::GetInstance().CreateFirstDevice());
// // //         camera.Open();  // Открытие камеры
// // //         camera.StartGrabbing();  // Начало захвата

// // //         CGrabResultPtr ptrGrabResult;
// // //         camera.RetrieveResult(5000, ptrGrabResult, TimeoutHandling_ThrowException);

// // //         if (ptrGrabResult->GrabSucceeded()) {
// // //             // Конвертация изображения Pylon в OpenCV Mat
// // //             Mat image(Size(ptrGrabResult->GetWidth(), ptrGrabResult->GetHeight()), CV_8UC1, ptrGrabResult->GetBuffer());

// // //             // Отображение изображения в OpenCV окне
// // //             imshow("Captured Image", image);
// // //             waitKey(0);  // Ожидание нажатия клавиши
// // //         } else {
// // //             QMessageBox::warning(this, "Ошибка", "Не удалось захватить изображение");
// // //         }

// // //         camera.Close();  // Закрытие камеры
// // //         PylonTerminate();  // Завершение работы Pylon
// // //     } catch (const GenericException &e) {
// // //         QMessageBox::critical(this, "Ошибка Pylon", e.GetDescription());
// // //     }

// // // }

// // // MainWindow::~MainWindow() {
// // //     delete ui;  // Удаление UI, чтобы избежать утечек памяти
// // // }

// // #include "mainwindow.h"
// // #include <QMessageBox>
// // #include <pylon/PylonIncludes.h>
// // #include <opencv2/opencv.hpp>

// // using namespace Pylon;
// // using namespace cv;

// // MainWindow::MainWindow(QWidget *parent)
// //     : QMainWindow(parent), ui(new Ui::MainWindow) {
// //     ui->setupUi(this);

// //         try {
// //     // Пример подключения камеры и захвата изображения
// //         PylonInitialize();  // Инициализация Pylon

// //         CInstantCamera camera(CTlFactory::GetInstance().CreateFirstDevice());
// //         camera.Open();  // Открытие камеры
// //         camera.StartGrabbing();  // Начало захвата

// //     while (1)
// //     {
// //         CGrabResultPtr ptrGrabResult;
// //         camera.RetrieveResult(5000, ptrGrabResult, TimeoutHandling_ThrowException);

// //         if (ptrGrabResult->GrabSucceeded()) {
// //             // Конвертация изображения Pylon в OpenCV Mat
// //             Mat image(Size(ptrGrabResult->GetWidth(), ptrGrabResult->GetHeight()), CV_8UC1, ptrGrabResult->GetBuffer());

// //             // Отображение изображения в OpenCV окне
// //             imshow("Captured Image", image);
// //             continue;
        
// //             waitKey(0);  // Ожидание нажатия клавиши
// //         } else {
// //             QMessageBox::warning(this, "Ошибка", "Не удалось захватить изображение");
// //         }
// //     }
// //         camera.Close();  // Закрытие камеры
// //         PylonTerminate();  // Завершение работы Pylon
// //     } catch (const GenericException &e) {
// //         QMessageBox::critical(this, "Ошибка Pylon", e.GetDescription());
// //     }
// // }

// // MainWindow::~MainWindow() {
// //     delete ui;
// // }

// #include "mainwindow.h"
// #include "ui_mainwindow.h"
// #include <QMessageBox>
// #include <pylon/PylonIncludes.h>
// #include <opencv2/opencv.hpp>
// #include "CameraGUI.h"


// using namespace Pylon;
// using namespace cv;

// MainWindow::MainWindow(QWidget *parent)
//     : QMainWindow(parent), ui(new Ui::MainWindow), camera(new CameraGUI){
//     ui->setupUi(this);

// // Обновляем список камер при наведении мышки
//     connect(ui->cameraComboBox, &QComboBox::highlighted, this, &MainWindow::updateCameraList);

//     // Привязываем кнопки подключения и отключения
//     connect(ui->connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
//     connect(ui->disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);

// }

// MainWindow::~MainWindow() {
//     delete camera;
//     delete ui;

// }

// void MainWindow::updateCameraList() {
//     std::cout << "Обновление списка камер..." << std::endl;
//     ui->cameraComboBox->clear();  // Очищаем текущий список

//     // Получаем список доступных камер
//     auto cameraList = camera->detectCameras();
//     if (cameraList.empty()) {
//         std::cerr << "Нет доступных камер для отображения." << std::endl;
//     } else {
//         for (const auto& cameraName : cameraList) {
//             ui->cameraComboBox->addItem(QString::fromStdString(cameraName));  // Добавляем камеры в ComboBox
//         }
//         std::cout << "Список камер обновлён." << std::endl;
//     }
// }


// void MainWindow::onConnectButtonClicked() {
//     std::string selectedCamera = ui->cameraComboBox->currentText().toStdString();

//     if (selectedCamera.empty()) {
//         std::cerr << "Выберите камеру для подключения." << std::endl;
//         return;
//     }

//     if (camera->connectToCamera(selectedCamera)) {
//         std::cout << "Камера " << selectedCamera << " успешно подключена." << std::endl;
//     } else {
//         std::cerr << "Не удалось подключить камеру " << selectedCamera << "." << std::endl;
//     }
// }

// void MainWindow::onDisconnectButtonClicked() {
//     camera->disconnectCamera();
//     std::cout << "Камера успешно отключена." << std::endl;
// }


// // Переопределяем enterEvent для обновления списка камер при наведении на окно
// void MainWindow::enterEvent(QEvent *event) {
//     updateCameraList();  // Обновляем список камер
//     QWidget::enterEvent(event);  // Вызываем базовый метод
// }

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <iostream>  // Для вывода отладочной информации
#include <QMessageBox>  // Для сообщений
#include <QPixmap>
#include <QImage>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), camera(new CameraGUI) {
    ui->setupUi(this);  // Инициализация интерфейса


ui->photoLabel->setAlignment(Qt::AlignCenter);  // Центрируем изображение
ui->photoLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);  // Позволяем изменять размер изображения

    // Подключаем сигнал открытия ComboBox к слоту обновления списка камер
    connect(ui->updateCameraButton, &QPushButton::clicked, this, &MainWindow::updateCameraList);

    // Подключаем кнопки к слотам
    connect(ui->connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
    connect(ui->disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
    connect(ui->captureButton, &QPushButton::clicked,this,&MainWindow::onCaptureButtonClicked);}

MainWindow::~MainWindow() {
    delete camera;  // Освобождаем память, чтобы избежать утечек
    delete ui;
}

void MainWindow::updateCameraList() {
    std::cout << "Обновление списка камер..." << std::endl;
    ui->cameraComboBox->clear();  // Очищаем текущий список

    // Получаем список доступных камер
    auto cameraList = camera->detectCameras();
    if (cameraList.empty()) {
        std::cerr << "Нет доступных камер для отображения." << std::endl;
    } else {
        for (const auto& cameraName : cameraList) {
            ui->cameraComboBox->addItem(QString::fromStdString(cameraName));  // Добавляем камеры в ComboBox
        }
        std::cout << "Список камер обновлён." << std::endl;
    }
}

void MainWindow::onConnectButtonClicked() {
    std::string selectedCamera = ui->cameraComboBox->currentText().toStdString();

    if (selectedCamera.empty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите камеру для подключения.");
        return;
    }

    if (camera->connectToCamera(selectedCamera)) {
        QMessageBox::information(this, "Успех", "Камера успешно подключена.");
    } else {
        QMessageBox::warning(this, "Ошибка", "Не удалось подключить камеру.");
    }
}

void MainWindow::onDisconnectButtonClicked() {
    camera->disconnectCamera();
    QMessageBox::information(this, "Успех", "Камера успешно отключена.");
}



void MainWindow::onCaptureButtonClicked() {
    if (!camera->isConnected()) {
        QMessageBox::warning(this, "Ошибка", "Камера не подключена.");
        return;
    }

    // Захват изображения с камеры
    cv::Mat frame = camera->captureImage();
    if (frame.empty()) {
        QMessageBox::warning(this, "Ошибка", "Не удалось сделать фото.");
        return;
    }
    std::cout << frame.channels() << "Число каналов"<< std::endl;
    std::cout << frame.type();
    // Конвертация OpenCV Mat в QImage
    QImage qimg(frame.data, frame.cols, frame.rows, frame.step, QImage::Format_MonoLSB);
    QPixmap pixmap = QPixmap::fromImage(qimg);

    // Отображение изображения в QLabel
    ui->photoLabel->setPixmap(pixmap.scaled(ui->photoLabel->size(), Qt::KeepAspectRatio));
}