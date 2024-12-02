#include "DriftAnalyzer.h"
#include <cmath>
#include <QtDebug>

DriftAnalyzer::DriftAnalyzer(QObject* parent) : QObject(parent) {}
DriftAnalyzer::~DriftAnalyzer() {}




std::vector<double> DriftAnalyzer::analyzeDrift(const std::vector<cv::Mat>& images, const cv::Size& patternSize) {
    detailedDrift.clear();
    std::vector<double> averageDrift;

    if (images.empty()) {
        qWarning("Images vector is empty!");
        return averageDrift;
    }

    // Центр изображения
    cv::Point2f imageCenter(images[0].cols / 2.0f, images[0].rows / 2.0f);

    for (size_t i = 0; i < images.size(); ++i) {
        const auto& image = images[i];
        if (image.empty()) {
            qWarning("Image at index %zu is empty!", i);
            averageDrift.push_back(-1);
            detailedDrift.emplace_back();
            continue;
        }

        std::vector<cv::Point2f> corners;
        bool found = cv::findChessboardCorners(image, patternSize, corners);

        if (!found) {
            qWarning("Corners not found on image at index %zu", i);
            averageDrift.push_back(-1);
            detailedDrift.emplace_back();
            continue;
        }

        std::vector<double> channelDrift;
        double totalDrift = 0.0;

        for (size_t j = 0; j < corners.size(); ++j) {
            // Сдвиг относительно центра изображения
            double dx = corners[j].x - imageCenter.x;
            double dy = corners[j].y - imageCenter.y;
            double distance = std::sqrt(dx * dx + dy * dy);

            channelDrift.push_back(distance);
            totalDrift += distance;
        }

        detailedDrift.push_back(channelDrift);
        averageDrift.push_back(totalDrift / corners.size());
    }

    return averageDrift;
}



// std::vector<double> DriftAnalyzer::analyzeDrift(const std::vector<cv::Mat>& images, const cv::Size& patternSize) {
//     detailedDrift.clear();
//     std::vector<double> averageDrift;

//     if (images.empty()) {
//         qWarning("Images vector is empty!");
//         return averageDrift;
//     }

//     std::vector<cv::Point2f> referenceCorners;
//     bool referenceFound = cv::findChessboardCorners(images[8], patternSize, referenceCorners);

//     if (!referenceFound) {
//         qWarning("Reference corners not found on the first image.");
//         return averageDrift;
//     }
//     for (size_t i = 0; i < images.size(); ++i) {
//         const auto& image = images[i];
//         if (image.empty()) {
//             qWarning("Image at index %zu is empty!", i);
//             averageDrift.push_back(-1);
//             detailedDrift.emplace_back();
//             continue;
//         }

//         std::vector<cv::Point2f> corners;
//         bool found = cv::findChessboardCorners(image, patternSize, corners);

//         if (!found) {
//             qWarning("Corners not found on image at index %zu", i);
//             averageDrift.push_back(-1);
//             detailedDrift.emplace_back();
//             continue;
//         }

//         std::vector<double> channelDrift;
//         double totalDrift = 0.0;

//         for (size_t j = 0; j < corners.size(); ++j) {
//             double dx = corners[j].x - referenceCorners[j].x;
//             double dy = corners[j].y - referenceCorners[j].y;
//             double distance = std::sqrt(dx * dx + dy * dy);

//             channelDrift.push_back(distance);
//             totalDrift += distance;
//         }

//         detailedDrift.push_back(channelDrift);
//         averageDrift.push_back(totalDrift / corners.size());
//     }

//     return averageDrift;
// }

const std::vector<std::vector<double>>& DriftAnalyzer::getDetailedDrift() const {
    return detailedDrift;
}
