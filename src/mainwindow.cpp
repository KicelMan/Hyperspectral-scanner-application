// #include "MainWindow.h"
// #include "ui_mainwindow.h"

// MainWindow::MainWindow(QWidget* parent)
//     : QMainWindow(parent), ui(new Ui::MainWindow),serialPort(new QSerialPort(this)){
//     ui->setupUi(this);
//     spdlog::info("MainWindow initialized.");

//     // Заполняем список доступных камер при запуске
//     updateCameraList();

// //Получение изображений
//     connect(ui->connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
//     connect(ui->disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
//     connect(ui->captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
//     connect(ui->startVideoButton, &QPushButton::clicked, this, &MainWindow::onStartVideoButtonClicked);
//     connect(ui->stopButton, &QPushButton::clicked, this, &MainWindow::onStopButtonClicked);


// //Работа с последовательным портом
//      connect(ui->connectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onConnectSerialPortClicked);
//     connect(ui->disconnectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onDisconnectSerialPortClicked);
//     connect(ui->turnOnButton, &QPushButton::clicked, this, &MainWindow::onTurnOnButtonClicked);
//     connect(ui->turnOffButton, &QPushButton::clicked, this, &MainWindow::onTurnOffButtonClicked);
//     connect(ui->updateSerialPortsButton, &QPushButton::clicked, this, &MainWindow::populateSerialPortList);

// channelRadioButtons = {
//     ui->radioButton_1,
//     ui->radioButton_2,
//     ui->radioButton_3,
//     ui->radioButton_4,
//     ui->radioButton_5,
//     ui->radioButton_6,
//     ui->radioButton_7,
//     ui->radioButton_8,
//     ui->radioButton_9,
//     ui->radioButton_10,
//     ui->radioButton_11,
//     ui->radioButton_12,
//     ui->radioButton_13,
//     ui->radioButton_14,
//     ui->radioButton_15,
//     ui->radioButton_16,
//     ui->radioButton_17,
//     ui->radioButton_18,
//     ui->radioButton_19,
//     ui->radioButton_20
// };

//     connect(ui->exposureSlider, &QSlider::valueChanged, this, &MainWindow::onExposureSliderValueChanged);
//     connect(ui->gainSlider, &QSlider::valueChanged, this, &MainWindow::onGainSliderValueChanged);

// // Инициализация гистограммы
//     chart = new QChart();
//     chartView = new QChartView(chart);
//     chartView->setRenderHint(QPainter::Antialiasing);
//     ui->horizontalLayout->addWidget(chartView);

// }

// MainWindow::~MainWindow() {
//     isCapturingVideo = false;
//     if (videoCaptureThread.joinable()) {
//         videoCaptureThread.join();
//     }

//     if (serialPort->isOpen()) {
//         serialPort->close();
//     }

//     delete ui;
//     spdlog::info("MainWindow destroyed.");
// }

// void MainWindow::updateCameraList() {
//     auto cameras = cameraGUI.detectCameras();
//     ui->cameraComboBox->clear();
//     for (const auto& camera : cameras) {
//         ui->cameraComboBox->addItem(QString::fromStdString(camera));
//     }
//     spdlog::info("Camera list updated with {} cameras.", cameras.size());
// }

// void MainWindow::onConnectButtonClicked() {
//     QString selectedCamera = ui->cameraComboBox->currentText();
//     if (cameraGUI.connectToCamera(selectedCamera.toStdString())) {
//         spdlog::info("Connected to camera: {}", selectedCamera.toStdString());
//     } else {
//         spdlog::warn("Failed to connect to camera: {}", selectedCamera.toStdString());
//     }
// }

// void MainWindow::onDisconnectButtonClicked() {
//     cameraGUI.disconnectCamera();
//     spdlog::info("Camera disconnected.");
// }

// void MainWindow::onCaptureButtonClicked() {
//     if (isCapturingVideo) {
//         spdlog::warn("Video capture is running. Please stop it before capturing a single image.");
//         return;
//     }

//     spdlog::info("Capturing image...");
//     std::thread([this]() {
//         if (!cameraGUI.isConnected()) {
//             spdlog::warn("Camera is not connected. Capture is not possible.");
//             return;
//         }

//         cv::Mat capturedImage = cameraGUI.captureImage();
//         if (capturedImage.empty()) {
//             spdlog::error("Error: Image capture failed.");
//             return;
//         }
//         updateLabelWithImage(capturedImage);
//         spdlog::info("Image successfully updated in QLabel.");
//     }).detach();
// }

// void MainWindow::onStartVideoButtonClicked() {
//     if (isCapturingVideo) {
//         spdlog::info("Video capture is already running.");
//         return;
//     }
//     if (!cameraGUI.isConnected()) {
//         spdlog::warn("Camera is not connected. Cannot start video capture.");
//         return;
//     }
//     isCapturingVideo = true;
//     cameraGUI.startGrabbing();

//     videoCaptureThread = std::thread([this]() {
//         while (isCapturingVideo) {
//             cv::Mat frame = cameraGUI.retrieveImage();
//             if (frame.empty()) {
//                 spdlog::error("Failed to capture frame.");
//                 continue;
//             }
//             updateLabelWithImage(frame);
//             std::this_thread::sleep_for(std::chrono::milliseconds(30));
//         }
//         cameraGUI.stopGrabbing();
//     });
// }

// void MainWindow::onStopButtonClicked() {
//     if (!isCapturingVideo) {
//         spdlog::info("Video capture is not running.");
//         return;
//     }
//     isCapturingVideo = false;
//     if (videoCaptureThread.joinable()) {
//         videoCaptureThread.join();
//     }
//     spdlog::info("Video capture stopped.");
// }

// void MainWindow::updateLabelWithImage(const cv::Mat& mat) {
//     QPixmap image = MatToPixmap(mat);
//     if (!image.isNull()) {
//         QMetaObject::invokeMethod(this, [this, image]() {
//             int w = ui->photoLabel->width();
//             int h = ui->photoLabel->height();
//             ui->photoLabel->setPixmap(image.scaled(w, h, Qt::KeepAspectRatio));
//         }, Qt::QueuedConnection);
//     } else {
//         spdlog::error("Error converting image to QPixmap.");
//     }
// }

// QPixmap MainWindow::MatToPixmap(cv::Mat src) {
//     QImage::Format format = QImage::Format_Grayscale8;
//     int bpp = src.channels();
//     if (bpp == 3)
//         format = QImage::Format_RGB888;
//     QImage img(src.data, src.cols, src.rows, static_cast<int>(src.step), format);
//     if (bpp == 3)
//         return QPixmap::fromImage(img.rgbSwapped());
//     return QPixmap::fromImage(img);
// }

// void MainWindow::closeEvent(QCloseEvent* event) {
//     onStopButtonClicked();  // Останавливаем захват видео, если он запущен
//     QMainWindow::closeEvent(event);
// }





// void MainWindow::onUpdateSerialPortsClicked() {
//     populateSerialPortList();
// }


// void MainWindow::populateSerialPortList() {
//     ui->serialPortComboBox->clear();
//     foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
//         ui->serialPortComboBox->addItem(info.portName());
//     }
// }

// void MainWindow::onConnectSerialPortClicked() {
//     QString portName = ui->serialPortComboBox->currentText();
//     if (portName.isEmpty()) {
//         spdlog::warn("Выберите последовательный порт.");
//         return;
//     }
//     serialPort->setPortName(portName);
//     serialPort->setBaudRate(QSerialPort::Baud115200);
//     serialPort->setDataBits(QSerialPort::Data8);
//     serialPort->setParity(QSerialPort::NoParity);
//     serialPort->setStopBits(QSerialPort::OneStop);
//     if (serialPort->open(QIODevice::ReadWrite)) {
//         spdlog::info("Последовательный порт открыт.");
//     } else {
//         spdlog::error("Не удалось открыть последовательный порт.");
//     }
// }

// void MainWindow::onDisconnectSerialPortClicked() {
//     if (serialPort->isOpen()) {
//         serialPort->close();
//         spdlog::info("Последовательный порт закрыт.");
//     }
// }

// void MainWindow::sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue) {
//     uint8_t pwmLsb = pwmValue & 0xFF;
//     uint8_t pwmMsb = (pwmValue >> 8) & 0xFF;
//     QByteArray bytesToSend;
//     bytesToSend.append(0x01);  // Команда включения канала
//     bytesToSend.append(channelNumber);
//     bytesToSend.append(pwmMsb);
//     bytesToSend.append(pwmLsb);

//     if (serialPort->isOpen()) {
//         serialPort->write(bytesToSend);
//         serialPort->flush();
//     } else {
//         spdlog::warn("Последовательный порт не открыт.");
//     }
// }

// void MainWindow::enableChannel(int userChannel) {
//     uint8_t realChannel = static_cast<uint8_t>(userChannel);  // Если есть отображение, примените его здесь
//     uint16_t pwmValue = ui->brightnessSlider->value();  // Получаем значение яркости из слайдера
//     sendPwmValueToChannel(realChannel, pwmValue);
// }

// void MainWindow::disableChannel(int userChannel) {
//     uint8_t realChannel = static_cast<uint8_t>(userChannel);
//     uint16_t pwmValue = 0;  // Устанавливаем яркость в 0 для выключения канала
//     sendPwmValueToChannel(realChannel, pwmValue);
// }

// void MainWindow::onTurnOnButtonClicked() {
//     for (int i = 0; i < channelRadioButtons.size(); ++i) {
//         if (channelRadioButtons[i]->isChecked()) {
//             enableChannel(i);
//         }
//     }
// }

// void MainWindow::onTurnOffButtonClicked() {
//     for (int i = 0; i < channelRadioButtons.size(); ++i) {
//         if (channelRadioButtons[i]->isChecked()) {
//             disableChannel(i);
//         }
//     }
// }


#include "MainWindow.h"
#include "ui_mainwindow.h"
#include <QSerialPortInfo>
#include <QMessageBox>
#include <QDebug>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QChartView>
#include <QBarSet>
#include <QBarSeries>
#include <QValueAxis>
#include <QBarCategoryAxis>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), serialPort(new QSerialPort(this)) {
    ui->setupUi(this);
    spdlog::info("MainWindow initialized.");

    // Заполняем список доступных камер при запуске
    updateCameraList();

    // Получение изображений
    connect(ui->connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
    connect(ui->disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
    connect(ui->captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
    connect(ui->startVideoButton, &QPushButton::clicked, this, &MainWindow::onStartVideoButtonClicked);
    connect(ui->stopButton, &QPushButton::clicked, this, &MainWindow::onStopButtonClicked);

    // Работа с последовательным портом
    connect(ui->connectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onConnectSerialPortClicked);
    connect(ui->disconnectSerialPortButton, &QPushButton::clicked, this, &MainWindow::onDisconnectSerialPortClicked);
    connect(ui->turnOnButton, &QPushButton::clicked, this, &MainWindow::onTurnOnButtonClicked);
    connect(ui->turnOffButton, &QPushButton::clicked, this, &MainWindow::onTurnOffButtonClicked);
    connect(ui->updateSerialPortsButton, &QPushButton::clicked, this, &MainWindow::onUpdateSerialPortsClicked);

    // Управление экспозицией и усилением
    connect(ui->exposureSlider, &QSlider::valueChanged, this, &MainWindow::onExposureSliderValueChanged);
    connect(ui->gainSlider, &QSlider::valueChanged, this, &MainWindow::onGainSliderValueChanged);

    // Инициализируем список радиокнопок каналов
    channelRadioButtons = {
        ui->radioButton_1,
        ui->radioButton_2,
        ui->radioButton_3,
        ui->radioButton_4,
        ui->radioButton_5,
        ui->radioButton_6,
        ui->radioButton_7,
        ui->radioButton_8,
        ui->radioButton_9,
        ui->radioButton_10,
        ui->radioButton_11,
        ui->radioButton_12,
        ui->radioButton_13,
        ui->radioButton_14,
        ui->radioButton_15,
        ui->radioButton_16,
        ui->radioButton_17,
        ui->radioButton_18,
        ui->radioButton_19,
        ui->radioButton_20
    };

    // Инициализация гистограммы
    chart = new QChart();
    barSet = new QBarSet("Intensity");
    barSeries = new QBarSeries();
    barSeries->append(barSet);
    chart->addSeries(barSeries);
    chart->setTitle("Гистограмма интенсивности");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    // Настройка осей
    QBarCategoryAxis* axisX = new QBarCategoryAxis();
    QStringList categories;
    for (int i = 0; i < 256; ++i)
        categories << QString::number(i);
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    barSeries->attachAxis(axisX);

    QValueAxis* axisY = new QValueAxis();
    axisY->setRange(0, 1000); // Начальный диапазон, изменяется динамически
    chart->addAxis(axisY, Qt::AlignLeft);
    barSeries->attachAxis(axisY);

    // Создаём QChartView и помещаем его в QGraphicsView
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    QGraphicsScene* scene = new QGraphicsScene(this);
    scene->addWidget(chartView);
    ui->graphicsView->setScene(scene);
}

MainWindow::~MainWindow() {
    isCapturingVideo = false;
    if (videoCaptureThread.joinable()) {
        videoCaptureThread.join();
    }

    if (serialPort->isOpen()) {
        serialPort->close();
    }

    delete ui;
    spdlog::info("MainWindow destroyed.");
}

void MainWindow::updateCameraList() {
    auto cameras = cameraGUI.detectCameras();
    ui->cameraComboBox->clear();
    for (const auto& camera : cameras) {
        ui->cameraComboBox->addItem(QString::fromStdString(camera));
    }
    spdlog::info("Camera list updated with {} cameras.", cameras.size());
}

void MainWindow::onConnectButtonClicked() {
    QString selectedCamera = ui->cameraComboBox->currentText();
    if (cameraGUI.connectToCamera(selectedCamera.toStdString())) {
        spdlog::info("Connected to camera: {}", selectedCamera.toStdString());
    } else {
        spdlog::warn("Failed to connect to camera: {}", selectedCamera.toStdString());
    }
}

void MainWindow::onDisconnectButtonClicked() {
    cameraGUI.disconnectCamera();
    spdlog::info("Camera disconnected.");
}

void MainWindow::onCaptureButtonClicked() {
    if (isCapturingVideo) {
        spdlog::warn("Video capture is running. Please stop it before capturing a single image.");
        return;
    }

    spdlog::info("Capturing image...");
    std::thread([this]() {
        if (!cameraGUI.isConnected()) {
            spdlog::warn("Camera is not connected. Capture is not possible.");
            return;
        }

        cv::Mat capturedImage = cameraGUI.captureImage();
        if (capturedImage.empty()) {
            spdlog::error("Error: Image capture failed.");
            return;
        }
        updateLabelWithImage(capturedImage);
        updateHistogram(capturedImage);
        spdlog::info("Image successfully updated in QLabel.");
    }).detach();
}

void MainWindow::onStartVideoButtonClicked() {
    if (isCapturingVideo) {
        spdlog::info("Video capture is already running.");
        return;
    }
    if (!cameraGUI.isConnected()) {
        spdlog::warn("Camera is not connected. Cannot start video capture.");
        return;
    }
    isCapturingVideo = true;
    cameraGUI.startGrabbing();

    videoCaptureThread = std::thread([this]() {
        while (isCapturingVideo) {
            cv::Mat frame = cameraGUI.retrieveImage();
            if (frame.empty()) {
                spdlog::error("Failed to capture frame.");
                continue;
            }
            updateLabelWithImage(frame);
            updateHistogram(frame);
            std::this_thread::sleep_for(std::chrono::milliseconds(30));
        }
        cameraGUI.stopGrabbing();
    });
}

void MainWindow::onStopButtonClicked() {
    if (!isCapturingVideo) {
        spdlog::info("Video capture is not running.");
        return;
    }
    isCapturingVideo = false;
    if (videoCaptureThread.joinable()) {
        videoCaptureThread.join();
    }
    spdlog::info("Video capture stopped.");
}

void MainWindow::updateLabelWithImage(const cv::Mat& mat) {
    QPixmap image = MatToPixmap(mat);
    if (!image.isNull()) {
        QMetaObject::invokeMethod(this, [this, image]() {
            int w = ui->photoLabel->width();
            int h = ui->photoLabel->height();
            ui->photoLabel->setPixmap(image.scaled(w, h, Qt::KeepAspectRatio));
        }, Qt::QueuedConnection);
    } else {
        spdlog::error("Error converting image to QPixmap.");
    }
}

QPixmap MainWindow::MatToPixmap(cv::Mat src) {
    QImage::Format format = QImage::Format_Grayscale8;
    int bpp = src.channels();
    if (bpp == 3)
        format = QImage::Format_RGB888;
    QImage img(src.data, src.cols, src.rows, static_cast<int>(src.step), format);
    if (bpp == 3)
        return QPixmap::fromImage(img.rgbSwapped());
    return QPixmap::fromImage(img);
}

void MainWindow::closeEvent(QCloseEvent* event) {
    onStopButtonClicked();  // Останавливаем захват видео, если он запущен
    QMainWindow::closeEvent(event);
}

void MainWindow::populateSerialPortList() {
    ui->serialPortComboBox->clear();
    foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {
        ui->serialPortComboBox->addItem(info.portName());
    }
}

void MainWindow::onConnectSerialPortClicked() {
    QString portName = ui->serialPortComboBox->currentText();
    if (portName.isEmpty()) {
        spdlog::warn("Выберите последовательный порт.");
        return;
    }
    serialPort->setPortName(portName);
    serialPort->setBaudRate(QSerialPort::Baud115200);
    serialPort->setDataBits(QSerialPort::Data8);
    serialPort->setParity(QSerialPort::NoParity);
    serialPort->setStopBits(QSerialPort::OneStop);
    if (serialPort->open(QIODevice::ReadWrite)) {
        spdlog::info("Последовательный порт открыт.");
    } else {
        spdlog::error("Не удалось открыть последовательный порт.");
    }
}

void MainWindow::onDisconnectSerialPortClicked() {
    if (serialPort->isOpen()) {
        serialPort->close();
        spdlog::info("Последовательный порт закрыт.");
    }
}

void MainWindow::sendPwmValueToChannel(uint8_t channelNumber, uint16_t pwmValue) {
    uint8_t pwmLsb = pwmValue & 0xFF;
    uint8_t pwmMsb = (pwmValue >> 8) & 0xFF;
    QByteArray bytesToSend;
    bytesToSend.append(0x01);  // Команда включения канала
    bytesToSend.append(channelNumber);
    bytesToSend.append(pwmMsb);
    bytesToSend.append(pwmLsb);

    if (serialPort->isOpen()) {
        serialPort->write(bytesToSend);
        serialPort->flush();
        spdlog::info("Отправлена команда: 0x01, {}, {:02X}, {:02X}", channelNumber, pwmMsb, pwmLsb);
    } else {
        spdlog::warn("Последовательный порт не открыт.");
    }
}

void MainWindow::enableChannel(int userChannel) {
    if (channelMapping.contains(userChannel)) {
        uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
        uint16_t pwmValue = ui->brightnessSlider->value();  // Получаем значение яркости из слайдера
        sendPwmValueToChannel(realChannel, pwmValue);
    } else {
        spdlog::warn("Неверный номер пользовательского канала: {}", userChannel);
    }
}

void MainWindow::disableChannel(int userChannel) {
    if (channelMapping.contains(userChannel)) {
        uint8_t realChannel = static_cast<uint8_t>(channelMapping[userChannel]);
        uint16_t pwmValue = 0;  // Устанавливаем яркость в 0 для выключения канала
        sendPwmValueToChannel(realChannel, pwmValue);
    } else {
        spdlog::warn("Неверный номер пользовательского канала: {}", userChannel);
    }
}

void MainWindow::onTurnOnButtonClicked() {
    for (int i = 0; i < channelRadioButtons.size(); ++i) {
        if (channelRadioButtons[i]->isChecked()) {
            enableChannel(i);
        }
    }
}

void MainWindow::onTurnOffButtonClicked() {
    for (int i = 0; i < channelRadioButtons.size(); ++i) {
        if (channelRadioButtons[i]->isChecked()) {
            disableChannel(i);
        }
    }
}

void MainWindow::onUpdateSerialPortsClicked() {
    populateSerialPortList();
}

void MainWindow::onExposureSliderValueChanged(int value) {
    cameraGUI.setExposure(static_cast<double>(value));
    ui->exposureLabel->setText(QString("Экспозиция: %1").arg(value));
    spdlog::info("Установлено значение экспозиции: {}", value);
}

void MainWindow::onGainSliderValueChanged(int value) {
    cameraGUI.setGain(static_cast<double>(value));
    ui->gainLabel->setText(QString("Усиление: %1").arg(value));
    spdlog::info("Установлено значение усиления: {}", value);
}

void MainWindow::updateHistogram(const cv::Mat& image) {
    // Преобразуем изображение в формат Grayscale, если оно цветное
    cv::Mat grayImage;
    if (image.channels() == 3) {
        cv::cvtColor(image, grayImage, cv::COLOR_BGR2GRAY);
    } else {
        grayImage = image.clone();
    }

    // Вычисляем гистограмму
    int histSize = 256;
    float range[] = { 0, 256 };
    const float* histRange = { range };
    cv::Mat hist;
    cv::calcHist(&grayImage, 1, 0, cv::Mat(), hist, 1, &histSize, &histRange, true, false);

    // Обновляем данные в barSet
for (int i = 0; i < barSet->count(); ++i) {
    barSet->replace(i, 0);  // or another default value
}
    for (int i = 0; i < histSize; ++i) {
        barSet->append(hist.at<float>(i));
    }

    // Обновляем диапазон Y-оси, если необходимо
    float maxVal = hist.at<float>(0);
    for (int i = 1; i < histSize; ++i) {
        if (hist.at<float>(i) > maxVal)
            maxVal = hist.at<float>(i);
    }

    QValueAxis* axisY = qobject_cast<QValueAxis*>(chart->axisY());
    if (axisY) {
        axisY->setRange(0, maxVal * 1.1);  // Немного увеличиваем верхнюю границу
    }
}
