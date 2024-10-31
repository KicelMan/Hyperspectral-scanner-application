// #ifndef CAMERAGUI_H
// #define CAMERAGUI_H

// #include <pylon/PylonIncludes.h>
// #include <opencv2/opencv.hpp>
// #include <vector>
// #include <string>
// #include <QImage>
// #include "logger.h"

// using namespace Pylon;

// class CameraGUI {
// public:
//     CameraGUI();
//     ~CameraGUI();

//     bool isConnected() const;
//     std::vector<std::string> detectCameras();
//     bool connectToCamera(const std::string& cameraName);
//     void disconnectCamera();
//     cv::Mat captureImage();

//     void startGrabbing();
//     void stopGrabbing();
//     bool isGrabbing() const;
//     cv::Mat retrieveImage();

// private:
//     void setMono8Format();

//     CInstantCamera camera;
//     bool connected;
// };

// #endif // CAMERAGUI_H
#ifndef CAMERAGUI_H
#define CAMERAGUI_H

#include <pylon/PylonIncludes.h>
#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include <QImage>
#include "logger.h"
#include <GenApi/GenApi.h> // Добавлено для доступа к GenApi::CFloatPtr

using namespace Pylon;

class CameraGUI {
public:
    CameraGUI();
    ~CameraGUI();

    bool isConnected() const;
    std::vector<std::string> detectCameras();
    bool connectToCamera(const std::string& cameraName);
    void disconnectCamera();
    cv::Mat captureImage();

    void startGrabbing();
    void stopGrabbing();
    bool isGrabbing() const;
    cv::Mat retrieveImage();

    // Методы для настройки камеры
    void setExposure(double exposureTime);  // В микросекундах
    void setGain(double gain);

private:
    void setMono8Format();

    CInstantCamera camera;
    bool connected;
};

#endif // CAMERAGUI_H
