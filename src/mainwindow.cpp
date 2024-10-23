// // #include "mainwindow.h"
// // #include <QMessageBox>
// // #include <pylon/PylonIncludes.h>
// // #include <opencv2/opencv.hpp>
// // MainWindow::MainWindow(QWidget *parent)
// //     : QMainWindow(parent), ui(new Ui::MainWindow) {
// //     ui->setupUi(this);  // Инициализация интерфейса

// //     // Привязка сигнала нажатия кнопки к нашему слоту ОБРАЗЕЦ
// // //   connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::on_pushButton_clicked);


// //   // Пример подключения камеры и захвата изображения
// //     try {
// //         PylonInitialize();  // Инициализация Pylon

// //         CInstantCamera camera(CTlFactory::GetInstance().CreateFirstDevice());
// //         camera.Open();  // Открытие камеры
// //         camera.StartGrabbing();  // Начало захвата

// //         CGrabResultPtr ptrGrabResult;
// //         camera.RetrieveResult(5000, ptrGrabResult, TimeoutHandling_ThrowException);

// //         if (ptrGrabResult->GrabSucceeded()) {
// //             // Конвертация изображения Pylon в OpenCV Mat
// //             Mat image(Size(ptrGrabResult->GetWidth(), ptrGrabResult->GetHeight()), CV_8UC1, ptrGrabResult->GetBuffer());

// //             // Отображение изображения в OpenCV окне
// //             imshow("Captured Image", image);
// //             waitKey(0);  // Ожидание нажатия клавиши
// //         } else {
// //             QMessageBox::warning(this, "Ошибка", "Не удалось захватить изображение");
// //         }

// //         camera.Close();  // Закрытие камеры
// //         PylonTerminate();  // Завершение работы Pylon
// //     } catch (const GenericException &e) {
// //         QMessageBox::critical(this, "Ошибка Pylon", e.GetDescription());
// //     }

// // }

// // MainWindow::~MainWindow() {
// //     delete ui;  // Удаление UI, чтобы избежать утечек памяти
// // }

// #include "mainwindow.h"
// #include <QMessageBox>
// #include <pylon/PylonIncludes.h>
// #include <opencv2/opencv.hpp>

// using namespace Pylon;
// using namespace cv;

// MainWindow::MainWindow(QWidget *parent)
//     : QMainWindow(parent), ui(new Ui::MainWindow) {
//     ui->setupUi(this);

//         try {
//     // Пример подключения камеры и захвата изображения
//         PylonInitialize();  // Инициализация Pylon

//         CInstantCamera camera(CTlFactory::GetInstance().CreateFirstDevice());
//         camera.Open();  // Открытие камеры
//         camera.StartGrabbing();  // Начало захвата

//     while (1)
//     {
//         CGrabResultPtr ptrGrabResult;
//         camera.RetrieveResult(5000, ptrGrabResult, TimeoutHandling_ThrowException);

//         if (ptrGrabResult->GrabSucceeded()) {
//             // Конвертация изображения Pylon в OpenCV Mat
//             Mat image(Size(ptrGrabResult->GetWidth(), ptrGrabResult->GetHeight()), CV_8UC1, ptrGrabResult->GetBuffer());

//             // Отображение изображения в OpenCV окне
//             imshow("Captured Image", image);
//             continue;
        
//             waitKey(0);  // Ожидание нажатия клавиши
//         } else {
//             QMessageBox::warning(this, "Ошибка", "Не удалось захватить изображение");
//         }
//     }
//         camera.Close();  // Закрытие камеры
//         PylonTerminate();  // Завершение работы Pylon
//     } catch (const GenericException &e) {
//         QMessageBox::critical(this, "Ошибка Pylon", e.GetDescription());
//     }
// }

// MainWindow::~MainWindow() {
//     delete ui;
// }

#include "mainwindow.h"
#include <QMessageBox>
#include <pylon/PylonIncludes.h>
#include <opencv2/opencv.hpp>

using namespace Pylon;
using namespace cv;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    try {
        // Инициализация Pylon
        PylonInitialize();

        // Создание камеры и подключение к первой доступной
        CInstantCamera camera(CTlFactory::GetInstance().CreateFirstDevice());
        camera.Open();  // Открытие камеры

        // Запуск непрерывного захвата изображений
        camera.StartGrabbing(GrabStrategy_LatestImageOnly);  // Стратегия захвата последних кадров

        // Переменная для хранения результатов захвата
        CGrabResultPtr ptrGrabResult;

        // Цикл захвата видеопотока
        while (camera.IsGrabbing()) {
            // Получение результата захвата
            camera.RetrieveResult(5000, ptrGrabResult, TimeoutHandling_ThrowException);

            if (ptrGrabResult->GrabSucceeded()) {
                // Конвертация изображения Pylon в OpenCV Mat
                Mat frame(Size(ptrGrabResult->GetWidth(), ptrGrabResult->GetHeight()), 
                          CV_8UC1, ptrGrabResult->GetBuffer());

                // Отображение изображения в окне OpenCV
                imshow("Video Stream", frame);

                // Прерывание по нажатию клавиши 'q'
                if (waitKey(1) == 'q') {
                    break;
                }
            } else {
                QMessageBox::warning(this, "Ошибка", "Не удалось захватить изображение");
            }
        }

        // Завершение работы с камерой
        camera.Close();
        PylonTerminate();  // Завершение Pylon
    } catch (const GenericException &e) {
        QMessageBox::critical(this, "Ошибка Pylon", e.GetDescription());
    }
}

MainWindow::~MainWindow() {
    delete ui;
}
