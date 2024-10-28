#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QPixmap>
#include <QImage>
#include <iostream>
#include "logger.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), camera(new CameraGUI) {
    ui->setupUi(this);

    ui->photoLabel->setAlignment(Qt::AlignCenter);
    ui->photoLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    connect(ui->updateCameraButton, &QPushButton::clicked, this, &MainWindow::updateCameraList);
    connect(ui->connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
    connect(ui->disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
    connect(ui->captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
}

MainWindow::~MainWindow() {
    delete camera;
    delete ui;
}

void MainWindow::updateCameraList() {
    spdlog::info("Updating camera list...");
    ui->cameraComboBox->clear();

    auto cameraList = camera->detectCameras();
    if (cameraList.empty()) {
        spdlog::warn("No cameras available for display.");
    } else {
        for (const auto& cameraName : cameraList) {
            ui->cameraComboBox->addItem(QString::fromStdString(cameraName));
        }
        spdlog::info("Camera list updated.");
    }
}

void MainWindow::onConnectButtonClicked() {
    spdlog::info("Connecting to a camera...");
    std::string selectedCamera = ui->cameraComboBox->currentText().toStdString();

    if (selectedCamera.empty()) {
        spdlog::warn("No camera selected.");
        QMessageBox::warning(this, "Error", "Select a camera to connect.");
        return;
    }

    if (camera->connectToCamera(selectedCamera)) {
        spdlog::info("Camera connected successfully.");
      //  QMessageBox::information(this, "Success", "Camera connected successfully.");
    } else {
        spdlog::warn("Failed to connect to the camera.");
        QMessageBox::warning(this, "Error", "Failed to connect to the camera.");
    }
}

void MainWindow::onDisconnectButtonClicked() {
    spdlog::info("Disconnecting from a camera...");
    camera->disconnectCamera();
    spdlog::info("Camera disconnected successfully.");
   // QMessageBox::information(this, "Success", "Camera disconnected successfully.");
}

void MainWindow::onCaptureButtonClicked() {
    spdlog::info("Capturing an image from a camera...");
    if (!camera->isConnected()) {
        spdlog::warn("Camera is not connected.");
        QMessageBox::warning(this, "Error", "Camera is not connected.");
        return;
    }

    cv::Mat frame = camera->captureImage();
    if (frame.empty()) {
        spdlog::warn("Failed to capture image.");
        QMessageBox::warning(this, "Error", "Failed to capture image.");
        return;
    }
saveImageToResources(frame,"image.png");
    QImage qimg(frame.data, frame.cols, frame.rows, frame.step, QImage::Format_MonoLSB);
    QPixmap pixmap = QPixmap::fromImage(qimg);

    ui->photoLabel->setPixmap(pixmap.scaled(ui->photoLabel->size(), Qt::KeepAspectRatio));
}


void MainWindow::saveImageToResources(const cv::Mat& image, const std::string& filename) {
    try {
        // Создаем путь к папке resources
        std::string resourcesFolder = "./resources/";
        // Путь к файлу, который будет сохранен
        std::string filePath = resourcesFolder + filename;

        // Сохраняем изображение
        if (cv::imwrite(filePath, image)) {
            spdlog::info("Image saved successfully to {}", filePath);
        } else {
            spdlog::error("Failed to save image to {}", filePath);
        }
    } catch (const std::exception& e) {
        spdlog::error("Exception occurred while saving image: {}", e.what());
    }
}