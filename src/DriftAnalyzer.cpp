#include "DriftAnalyzer.h"
#include <QtDebug> // Для использования qWarning

DriftAnalyzer::DriftAnalyzer(QObject* parent) : QObject(parent) {}

DriftAnalyzer::~DriftAnalyzer() {}

std::vector<double> DriftAnalyzer::analyzeDrift(const std::vector<cv::Mat>& images, const cv::Size& patternSize) {
    // Очищаем предыдущие результаты
    detailedDrift.clear();
    std::vector<double> averageDrift;

    // Проверяем, есть ли изображения
    if (images.empty()) {
        qWarning("Images vector is empty!");
        return averageDrift;
    }

    // Проверяем, что первое изображение не пустое
    if (images[0].empty()) {
        qWarning("Reference image is empty!");
        return averageDrift;
    }

    // Ищем углы на первом (опорном) изображении
    std::vector<cv::Point2f> referenceCorners;
    bool referenceFound = cv::findChessboardCorners(images[0], patternSize, referenceCorners);

    if (!referenceFound) {
        qWarning("Reference corners not found on the first image.");
        return averageDrift;
    }

    // Обработка остальных изображений
    for (size_t i = 0; i < images.size(); ++i) {
        const auto& image = images[i];

        // Проверяем, что изображение не пустое
        if (image.empty()) {
            qWarning("Image at index %zu is empty!", i);
            averageDrift.push_back(-1); // Отметка для неудачного канала
            detailedDrift.emplace_back();
            continue;
        }

        // Поиск углов на текущем изображении
        std::vector<cv::Point2f> corners;
        bool found = cv::findChessboardCorners(image, patternSize, corners);

        if (!found) {
            qWarning("Corners not found on image at index %zu", i);
            averageDrift.push_back(-1); // Отметка для неудачного канала
            detailedDrift.emplace_back();
            continue;
        }

        // Рассчитываем отклонения
        std::vector<double> channelDrift;
        double totalDrift = 0.0;

        for (size_t j = 0; j < corners.size(); ++j) {
            double dx = corners[j].x - referenceCorners[j].x;
            double dy = corners[j].y - referenceCorners[j].y;
            double distance = std::sqrt(dx * dx + dy * dy);

            channelDrift.push_back(distance);
            totalDrift += distance;
        }

        // Сохраняем результаты
        detailedDrift.push_back(channelDrift);
        averageDrift.push_back(totalDrift / corners.size());
    }

    return averageDrift;
}


const std::vector<std::vector<double>>& DriftAnalyzer::getDetailedDrift() const {
    return detailedDrift;
}



// Функция для конвертации 16-битного изображения в 8-битное
cv::Mat convertTo8Bit(const cv::Mat& inputImage) {
    cv::Mat outputImage;
    // Нормализуем значения в диапазон [0, 255]
    double minVal, maxVal;
    cv::minMaxLoc(inputImage, &minVal, &maxVal); // Определяем минимальные и максимальные значения
    inputImage.convertTo(outputImage, CV_8UC1, 255.0 / (maxVal - minVal), -minVal * 255.0 / (maxVal - minVal));
    return outputImage;
}
