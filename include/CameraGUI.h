#ifndef CAMERAGUI_H
#define CAMERAGUI_H

#include <pylon/PylonIncludes.h>
#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include <QImage>
#include "logger.h"  // Включаем логгер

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
    

private:
    void setMono8Format();

    CInstantCamera camera;
    bool connected;
};

#endif // CAMERAGUI_H
