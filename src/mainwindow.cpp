#include "MainWindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    spdlog::info("MainWindow initialized.");

    // Заполняем список доступных камер при запуске
    updateCameraList();

    connect(ui->connectButton, &QPushButton::clicked, this, &MainWindow::onConnectButtonClicked);
    connect(ui->disconnectButton, &QPushButton::clicked, this, &MainWindow::onDisconnectButtonClicked);
    connect(ui->captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
}

MainWindow::~MainWindow() {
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
    spdlog::info("Capturing image...");
     std::thread([this]() {
    ui->photoLabel->setPixmap(QPixmap());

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
    spdlog::info("Image successfully updated in QLabel.");
}).detach();

}


QPixmap MainWindow::MatToPixmap(cv::Mat src)
{
    QImage::Format format=QImage::Format_Grayscale8;
    int bpp=src.channels();
    if(bpp==3)format=QImage::Format_RGB888;
    QImage img(src.cols,src.rows,format);
    uchar *sptr,*dptr;
    int linesize=src.cols*bpp;
    for(int y=0;y<src.rows;y++){
        sptr=src.ptr(y);
        dptr=img.scanLine(y);
        memcpy(dptr,sptr,linesize);
    }
    if(bpp==3)return QPixmap::fromImage(img.rgbSwapped());
    return QPixmap::fromImage(img);
}


// QImage MainWindow::matToQImage(const cv::Mat& mat) {
//     // Проверяем тип изображения
//     if (mat.type() == CV_8UC1) {  // Черно-белое изображение
//         QImage image(mat.cols, mat.rows, QImage::Format_Grayscale8);
//         for (int y = 0; y < mat.rows; ++y) {
//             const uchar* rowData = mat.ptr<uchar>(y);
//             uchar* imageData = image.scanLine(y);
//             std::memcpy(imageData, rowData, mat.cols);
//         }
//         return image;
//     } 
//     else if (mat.type() == CV_8UC3) {  // Цветное изображение
//         QImage image(mat.data, mat.cols, mat.rows, static_cast<int>(mat.step), QImage::Format_RGB888);
//         return image.rgbSwapped();  // Меняем порядок цветов с BGR на RGB
//     } 
//     else if (mat.type() == CV_8UC4) {  // Изображение с альфа-каналом
//         QImage image(mat.data, mat.cols, mat.rows, static_cast<int>(mat.step), QImage::Format_ARGB32);
//         return image;
//     } 
//     else {
//         spdlog::warn("Неизвестный формат изображения");
//         return QImage();  // Возвращаем пустое изображение в случае ошибки
//     }
// }

void MainWindow::updateLabelWithImage(const cv::Mat& mat) {

    QPixmap image = MatToPixmap(mat);
    // QImage image = matToQImage(mat);  // Преобразуем Mat в QImage
   
    if (!image.isNull()) {
        
                QMetaObject::invokeMethod(this, [this, image]() {
 int w = ui->photoLabel->width();
    int h = ui->photoLabel->height();
ui->photoLabel->setPixmap(image.scaled(w, h, Qt::KeepAspectRatio));});
        // ui->photoLabel->setScaledContents(true);  // Масштабируем изображение для корректного отображения
    } else {
        spdlog::error("Ошибка преобразования изображения в QImage.");
    }
}
