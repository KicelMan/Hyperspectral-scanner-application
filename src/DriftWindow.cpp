

#include "DriftWindow.h"
#include "ChannelConfig.h" // Для работы с конфигурацией каналов

#include <QVBoxLayout>
#include <QWheelEvent>
#include <QMessageBox>
#include <numeric>
#include <cmath>
#include <algorithm>
#include <QDateTime>
#include <QThread>

// #define CONFIG_DIR "O:/Projects/Hyperspectral-scanner-application/config"

    // std::string configPath = CONFIG_DIR "/channel_config.json";
    std::string configPath = "channel_config.json";


DriftWindow::DriftWindow(QWidget* parent) 
    : QDialog(parent), currentImageIndex(0) {
    setupUI();
}

DriftWindow::~DriftWindow() {}

void DriftWindow::setupUI() {
    QVBoxLayout* layout = new QVBoxLayout(this);

    // Ползунок для переключения изображений
    imageSlider = new QSlider(Qt::Horizontal, this);
    imageSlider->setTickPosition(QSlider::TicksBelow);
    layout->addWidget(imageSlider);
    connect(imageSlider, &QSlider::valueChanged, this, &DriftWindow::onImageSliderChanged);

    // Кнопка для экспорта в CSV
    exportButton = new QPushButton("Export to CSV", this);
    layout->addWidget(exportButton);
    connect(exportButton, &QPushButton::clicked, this, &DriftWindow::onExportToCSV);

    // Сцена и вид для визуализации изображения
    driftScene = new QGraphicsScene(this);
    driftView = new QGraphicsView(driftScene, this);
    driftView->setMinimumSize(600, 600);
    driftView->setDragMode(QGraphicsView::ScrollHandDrag);
    driftView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);

    layout->addWidget(driftView);
    setLayout(layout);
}

void DriftWindow::setDriftData(const std::vector<cv::Mat>& inputImages, const cv::Size& inputPatternSize) {
    images = inputImages;
    patternSize = inputPatternSize;

    // Настраиваем ползунок
    imageSlider->setMaximum(static_cast<int>(images.size()) - 1);

    // Находим углы шахматной доски для каждого изображения
    allCorners.clear();
    for (const auto& image : images) {
        std::vector<cv::Point2f> corners;
        cv::findChessboardCorners(image, patternSize, corners);
        allCorners.push_back(corners);
    }

    visualizeDrift();
}

void DriftWindow::visualizeDrift() {
    driftScene->clear();
    if (images.empty() || allCorners.empty()) return;

    cv::Mat baseImage = images[currentImageIndex].clone();
    cv::cvtColor(baseImage, baseImage, cv::COLOR_GRAY2BGR);

    const auto& corners = allCorners[currentImageIndex];
    for (const auto& corner : corners) {
        cv::circle(baseImage, corner, 5, cv::Scalar(0, 0, 255), -1);
    }

    QImage qImage(baseImage.data, baseImage.cols, baseImage.rows, static_cast<int>(baseImage.step), QImage::Format_RGB888);
    QPixmap pixmap = QPixmap::fromImage(qImage.rgbSwapped());
    driftScene->addPixmap(pixmap);
    driftScene->setSceneRect(pixmap.rect());
}

void DriftWindow::onImageSliderChanged(int value) {
    currentImageIndex = value;
    visualizeDrift();
}

void DriftWindow::onExportToCSV() {
    QString desktopPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString filePath = desktopPath + "/DriftData_" + timestamp + ".csv";

    writeDriftDataToCSV(filePath);
    QThread::sleep(2);
    // close();
    //QMessageBox::information(this, "Export Success", "File saved to Desktop: DriftData_" + timestamp + ".csv");
}
// void DriftWindow::writeDriftDataToCSV(const QString& filename) {
//     if (allCorners.empty()) {
//         qWarning("No data to export.");
//         return;
//     }

//     QFile file(filename);
//     if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
//         qWarning("Unable to create file.");
//         return;
//     }

//     QTextStream out(&file);
//     out << "Угол,Смещение_X,Смещение_Y,Канал\n";

//     // Эталонный канал (первое изображение)
//     const auto& referenceCorners = allCorners[0];
//     cv::Point2f center(0, 0);
//     for (const auto& corner : referenceCorners) {
//         center.x += corner.x;
//         center.y += corner.y;
//     }
//     center.x /= referenceCorners.size();
//     center.y /= referenceCorners.size();

//     std::vector<int> sortedIndices(referenceCorners.size());
//     std::iota(sortedIndices.begin(), sortedIndices.end(), 0);
//     std::sort(sortedIndices.begin(), sortedIndices.end(), [&](int i, int j) {
//         double dist1 = std::pow(referenceCorners[i].x - center.x, 2) + std::pow(referenceCorners[i].y - center.y, 2);
//         double dist2 = std::pow(referenceCorners[j].x - center.x, 2) + std::pow(referenceCorners[j].y - center.y, 2);
//         return dist1 < dist2;
//     });

//     // Записываем смещения
//     for (size_t channel = 0; channel < allCorners.size(); ++channel) {
//         const auto& corners = allCorners[channel];
//         if (corners.empty()) continue;

//         for (size_t i = 0; i < sortedIndices.size(); ++i) {
//             int index = sortedIndices[i];
//             double shiftX = corners[index].x - referenceCorners[index].x;
//             double shiftY = corners[index].y - referenceCorners[index].y;

//             out << i + 1 << ";" << shiftX << ";" << shiftY << ";" << channel << "\n";
//         }
//     }

//     file.close();
//     qInfo() << "Data successfully saved to" << filename;
// }


// void DriftWindow::writeDriftDataToCSV(const QString& filename) {
//     if (allCorners.empty()) {
//         qWarning("No data to export.");
//         return;
//     }

//     QFile file(filename);
//     if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
//         qWarning("Unable to create file.");
//         return;
//     }

//     QTextStream out(&file);
//     // out.setCodec("UTF-8"); // Устанавливаем кодировку UTF-8
//     out << "Номер угла";

//     // Записываем заголовки каналов
//     for (size_t channel = 0; channel < allCorners.size(); ++channel) {
//         out << ";Канал " << channel + 1;
//     }
//     out << "\n";

//     // Эталонный канал (первое изображение)
//     const auto& referenceCorners = allCorners[0];

//     if (referenceCorners.empty()) {
//         qWarning("Reference image corners are empty.");
//         return;
//     }

//     // Получаем размеры шахматной доски
//     int cols = patternSize.width;
//     int rows = patternSize.height;

//     // Углы: угловые, центральные
//     std::vector<int> selectedIndices = {
//         0,                     // Верхний левый
//         cols - 1,              // Верхний правый
//         cols * (rows - 1),     // Нижний левый
//         cols * rows - 1,       // Нижний правый
//         cols / 2 + (rows / 2) * cols,             // Центральный
//         cols / 2 - 1 + (rows / 2) * cols,         // Центральный левый
//         cols / 2 + (rows / 2 - 1) * cols,         // Центральный верхний
//         cols / 2 + 1 + (rows / 2) * cols,         // Центральный правый
//         cols / 2 + (rows / 2 + 1) * cols          // Центральный нижний
//     };

//     // Проверяем, что индексы валидны
//     selectedIndices.erase(
//         std::remove_if(selectedIndices.begin(), selectedIndices.end(), [&](int index) {
//             return index < 0 || index >= static_cast<int>(referenceCorners.size());
//         }),
//         selectedIndices.end()
//     );

//     // Записываем данные для выбранных углов
//     for (size_t i = 0; i < selectedIndices.size(); ++i) {
//         int index = selectedIndices[i];
//         out << "Угол " << i + 1;

//         for (size_t channel = 0; channel < allCorners.size(); ++channel) {
//             const auto& corners = allCorners[channel];

//             if (corners.empty() || index >= static_cast<int>(corners.size())) {
//                 out << ";NaN"; // Если данных нет, записываем NaN
//             } else {
//                 double shiftX = corners[index].x - referenceCorners[index].x;
//                 double shiftY = corners[index].y - referenceCorners[index].y;

//                 out << ";(" << shiftX << ", " << shiftY << ")";
//             }
//         }

//         out << "\n";
//     }

//     file.close();
//     qInfo() << "Data successfully saved to" << filename;
// }

void DriftWindow::wheelEvent(QWheelEvent* event) {
    if (event->modifiers() & Qt::ShiftModifier) {
        double scaleFactor = (event->angleDelta().y() > 0) ? 1.1 : 0.9;
        QPointF cursorPos = driftView->mapToScene(driftView->mapFromGlobal(event->globalPosition().toPoint()));
        driftView->scale(scaleFactor, scaleFactor);
        driftView->centerOn(cursorPos);
    } else {
        QDialog::wheelEvent(event);
    }
}



// void DriftWindow::writeDriftDataToCSV(const QString& filename) {
//     if (allCorners.empty()) {
//         qWarning("No data to export.");
//         return;
//     }

//     // Загружаем конфигурацию каналов
//     ChannelConfig config;
//     if (!config.loadFromFile(configPath)) {
//         qWarning("Failed to load channel configuration.");
//         return;
//     }

//     auto channels = config.getChannelsSortedByWavelength();

//     QFile file(filename);
//     if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
//         qWarning("Unable to create file.");
//         return;
//     }

//     QTextStream out(&file);
//     // out.setCodec("UTF-8"); // Устанавливаем кодировку UTF-8.

//     // Заголовок с углами и длинами волн
//     out << "Угол/Канал";
//     for (const auto& channel : channels) {
//         if (channel.enable) {
//             out << ";Канал (длина волны " << channel.wavelength << " нм)";
//         }
//     }
//     out << "\n";

//     // Эталонный канал (первое изображение)
//     const auto& referenceCorners = allCorners[0];

//     if (referenceCorners.empty()) {
//         qWarning("Reference image corners are empty.");
//         return;
//     }

//     // Получаем размеры шахматной доски
//     int cols = patternSize.width;
//     int rows = patternSize.height;

//     // Углы: угловые, центральные
//     std::vector<std::pair<QString, int>> selectedCorners = {
//         {"Верхний левый", 0},                          // Верхний левый
//         {"Верхний правый", cols - 1},                 // Верхний правый
//         {"Нижний левый", cols * (rows - 1)},          // Нижний левый
//         {"Нижний правый", cols * rows - 1},           // Нижний правый
//         {"Центральный", cols / 2 + (rows / 2) * cols},// Центральный
//         {"Центральный верхний", cols / 2 + (rows / 2 - 1) * cols},  // Центральный верхний
//         {"Центральный нижний", cols / 2 + (rows / 2 + 1) * cols},   // Центральный нижний
//         {"Центральный левый", cols / 2 - 1 + (rows / 2) * cols},    // Центральный левый
//         {"Центральный правый", cols / 2 + 1 + (rows / 2) * cols}    // Центральный правый
//     };

//     // Проверяем, что индексы валидны
//     selectedCorners.erase(
//         std::remove_if(selectedCorners.begin(), selectedCorners.end(), [&](const std::pair<QString, int>& corner) {
//             return corner.second < 0 || corner.second >= static_cast<int>(referenceCorners.size());
//         }),
//         selectedCorners.end()
//     );

//     // Записываем данные для выбранных углов
//     for (const auto& [cornerName, index] : selectedCorners) {
//         out << cornerName;

//         for (const auto& channel : channels) {
//             if (!channel.enable) continue;

//             const auto& corners = allCorners[channel.channel_number];
//             if (corners.empty() || index >= static_cast<int>(corners.size())) {
//                 out << ";NaN;NaN"; // Если данных нет, записываем NaN
//             } else {
//                 double shiftX = corners[index].x - referenceCorners[index].x;
//                 double shiftY = corners[index].y - referenceCorners[index].y;

//                 out << ";" << shiftX << ";" << shiftY;
//             }
//         }

//         out << "\n";
//     }

//     file.close();
//     qInfo() << "Data successfully saved to" << filename;
// }


#include <spdlog/spdlog.h>

void DriftWindow::writeDriftDataToCSV(const QString& filename) {
    spdlog::info("Starting writeDriftDataToCSV...");

    if (allCorners.empty()) {
        spdlog::warn("No data to export. allCorners is empty.");
        qWarning("No data to export.");
        return;
    }

    // Загружаем конфигурацию каналов
    ChannelConfig config;
    if (!config.loadFromFile(configPath)) {
        spdlog::error("Failed to load channel configuration from '{}'.", configPath);
        qWarning("Failed to load channel configuration.");
        return;
    }
    spdlog::info("Channel configuration loaded successfully.");

    auto channels = config.getChannelsSortedByWavelength();
    spdlog::info("Sorted {} channels by wavelength.", channels.size());

    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        spdlog::error("Failed to open file '{}' for writing.", filename.toStdString());
        qWarning("Unable to create file.");
        return;
    }

    QTextStream out(&file);

    // Формируем заголовок таблицы
    out << "Канал\\Угол";

    // Углы шахматной доски
    std::vector<QString> angleLabels = {
        "Верхний левый", "Верхний правый", "Нижний левый", "Нижний правый",
        "Центральный", "Центральный верхний", "Центральный нижний",
        "Центральный левый", "Центральный правый"
    };

    for (const auto& label : angleLabels) {
        out << ";" << label << " (X);" << label << " (Y)";
    }
    out << "\n";

    // Эталонный канал (первое изображение)
    const auto& referenceCorners = allCorners[8];
    if (referenceCorners.empty()) {
        spdlog::error("Reference image corners are empty.");
        qWarning("Reference image corners are empty.");
        return;
    }

    // Получаем размеры шахматной доски
    int cols = patternSize.width;
    int rows = patternSize.height;

    // Индексы углов
    std::vector<int> cornerIndices = {
        0,                          // Верхний левый
        cols - 1,                   // Верхний правый
        cols * (rows - 1),          // Нижний левый
        cols * rows - 1,            // Нижний правый
        cols / 2 + (rows / 2) * cols, // Центральный
        cols / 2 + (rows / 2) * cols + 1, // Центральный правый
        cols / 2 + (rows / 2) * cols - 1, // Центральный левый
        cols / 2 + ((rows / 2) - 1) * cols, // Центральный верхний
        cols / 2 + ((rows / 2) + 1) * cols, // Центральный нижний
        cols / 2,                   // Верхний центральный
        cols * (rows - 1) + cols / 2, // Нижний центральный
        (cols / 2 - 1),             // Верхний левый крайний
        (cols / 2 + 1),             // Верхний правый крайний
        cols * (rows - 1) + (cols / 2 - 1), // Нижний левый крайний
        cols * (rows - 1) + (cols / 2 + 1)  // Нижний правый крайний

    };

    // Проверяем, что индексы валидны
    cornerIndices.erase(
        std::remove_if(cornerIndices.begin(), cornerIndices.end(), [&](int index) {
            if (index < 0 || index >= static_cast<int>(referenceCorners.size())) {
                spdlog::warn("Invalid corner index '{}' skipped.", index);
                return true;
            }
            return false;
        }),
        cornerIndices.end()
    );

    // Записываем данные для каждого канала
    // for (const auto& channel : channels) {
    //     if (!channel.enable) continue;

    //     if (channel.channel_number >= allCorners.size()) {
    //         spdlog::warn("Channel number '{}' is out of bounds. Skipping.", channel.channel_number);
    //         continue;
    //     }

    //     const auto& corners = allCorners[channel.channel_number];
    //     if (corners.empty()) {
    //         spdlog::warn("No corners found for channel '{}'. Skipping.", channel.wavelength);
    //         continue;
    //     }

    //     // Записываем данные для канала
    //     out << channel.wavelength;

    //     // Записываем сдвиги для каждого угла
    //     for (const auto& index : cornerIndices) {
    //         if (index >= static_cast<int>(corners.size())) {
    //             spdlog::warn("Corner index '{}' is out of bounds for channel '{}'.", index, channel.wavelength);
    //             out << "; ;";
    //             continue;
    //         }

    //         // Расчет сдвигов
    //         double shiftX = corners[index].x - referenceCorners[index].x;
    //         double shiftY = corners[index].y - referenceCorners[index].y;

    //         spdlog::info("Channel {}: Corner {}: ShiftX={}, ShiftY={}", channel.wavelength, index, shiftX, shiftY);
    //         out << ";" << shiftX << ";" << shiftY;
    //     }

    //     out << "\n";
    // }

    for (const auto& channel : channels) {
    if (!channel.enable) continue;

    if (channel.channel_number >= allCorners.size()) {
        spdlog::warn("Channel number '{}' is out of bounds. Skipping.", channel.channel_number);
        continue;
    }

    const auto& corners = allCorners[channel.channel_number];
    if (corners.empty()) {
        spdlog::warn("No corners found for channel '{}'. Skipping.", channel.wavelength);
        continue;
    }

    // Записываем данные для канала
    out << channel.wavelength;

    // Записываем сдвиги для каждого угла
    for (const auto& index : cornerIndices) {
        if (index >= static_cast<int>(corners.size())) {
            spdlog::warn("Corner index '{}' is out of bounds for channel '{}'.", index, channel.wavelength);
            out << "; ;";
            continue;
        }

        // Расчет сдвигов относительно центра изображения
        double shiftX = corners[index].x - (images[0].cols / 2.0);
        double shiftY = corners[index].y - (images[0].rows / 2.0);

        spdlog::info("Channel {}: Corner {}: ShiftX={}, ShiftY={}", channel.wavelength, index, shiftX, shiftY);
        out << ";" << shiftX << ";" << shiftY;
    }

    out << "\n";
}


    file.close();
    spdlog::info("Data successfully saved to '{}'.", filename.toStdString());
}
