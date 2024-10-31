// #include "CameraGUI.h"
// #include <spdlog/spdlog.h>

// CameraGUI::CameraGUI() : connected(false) {
//     PylonInitialize();
//     spdlog::info("Camera initialized.");
// }

// CameraGUI::~CameraGUI() {
//     if (connected) {
//         camera.Close();
//     }
//     PylonTerminate();
// }

// bool CameraGUI::isConnected() const {
//     return camera.IsOpen();
// }

// std::vector<std::string> CameraGUI::detectCameras() {
//     std::vector<std::string> cameraList;
//     DeviceInfoList_t devices;
//     CTlFactory& factory = CTlFactory::GetInstance();
//     factory.EnumerateDevices(devices);

//     for (const auto& device : devices) {
//         cameraList.push_back(device.GetFriendlyName().c_str());
//     }
//     return cameraList;
// }

// bool CameraGUI::connectToCamera(const std::string& cameraName) {
//     DeviceInfoList_t devices;
//     CTlFactory& factory = CTlFactory::GetInstance();
//     factory.EnumerateDevices(devices);

//     for (const auto& device : devices) {
//         if (std::string(device.GetFriendlyName().c_str()) == cameraName) {
//             camera.Attach(factory.CreateDevice(device));
//             camera.Open();
//             connected = true;
//             setMono8Format();
//             spdlog::info("Connected to camera: {}", cameraName);
//             return true;
//         }
//     }
//     spdlog::warn("Failed to connect to camera: {}", cameraName);
//     return false;
// }

// void CameraGUI::setMono8Format() {
//     GenApi::INodeMap& nodeMap = camera.GetNodeMap();
//     GenApi::CEnumerationPtr pixelFormat(nodeMap.GetNode("PixelFormat"));
//     if (GenApi::IsAvailable(pixelFormat)) {
//         pixelFormat->FromString("Mono8");
//         spdlog::info("Set pixel format to Mono8.");
//     } else {
//         spdlog::warn("Failed to set pixel format to Mono8.");
//     }
// }

// void CameraGUI::disconnectCamera() {
//     if (connected) {
//         camera.Close();
//         connected = false;
//         spdlog::info("Camera disconnected.");
//     }
// }

// cv::Mat CameraGUI::captureImage() {
//     if (!camera.IsGrabbing()) {
//         camera.StartGrabbing(1);  // Захватываем один кадр
//     }

//     CGrabResultPtr ptrGrabResult;
//     camera.RetrieveResult(5000, ptrGrabResult, TimeoutHandling_ThrowException);

//     if (ptrGrabResult->GrabSucceeded()) {
//         cv::Mat image(ptrGrabResult->GetHeight(),
//                       ptrGrabResult->GetWidth(),
//                       CV_8UC1,
//                       ptrGrabResult->GetBuffer());
//         camera.StopGrabbing();
//         return image.clone();
//     } else {
//         std::string errorMessage = ptrGrabResult->GetErrorDescription().c_str();
//         spdlog::error("Capture error: {}", errorMessage);
//         return cv::Mat();
//     }
// }

// void CameraGUI::startGrabbing() {
//     if (!camera.IsGrabbing()) {
//         camera.StartGrabbing(Pylon::GrabStrategy_LatestImageOnly);
//         spdlog::info("Camera started grabbing.");
//     }
// }

// void CameraGUI::stopGrabbing() {
//     if (camera.IsGrabbing()) {
//         camera.StopGrabbing();
//         spdlog::info("Camera stopped grabbing.");
//     }
// }

// bool CameraGUI::isGrabbing() const {
//     return camera.IsGrabbing();
// }

// cv::Mat CameraGUI::retrieveImage() {
//     if (!camera.IsGrabbing()) {
//         spdlog::warn("Camera is not grabbing. Cannot retrieve image.");
//         return cv::Mat();
//     }

//     CGrabResultPtr ptrGrabResult;
//     camera.RetrieveResult(5000, ptrGrabResult, TimeoutHandling_ThrowException);

//     if (ptrGrabResult->GrabSucceeded()) {
//         cv::Mat image(ptrGrabResult->GetHeight(),
//                       ptrGrabResult->GetWidth(),
//                       CV_8UC1,
//                       ptrGrabResult->GetBuffer());
//         return image.clone();
//     } else {
//         std::string errorMessage = ptrGrabResult->GetErrorDescription().c_str();
//         spdlog::error("Capture error: {}", errorMessage);
//         return cv::Mat();
//     }
// }


#include "CameraGUI.h"
#include <spdlog/spdlog.h>
#include <GenApi/GenApi.h> // Добавлено для доступа к GenApi::CFloatPtr

CameraGUI::CameraGUI() : connected(false) {
    PylonInitialize();
    spdlog::info("Camera initialized.");
}

CameraGUI::~CameraGUI() {
    if (connected) {
        camera.Close();
    }
    PylonTerminate();
}

bool CameraGUI::isConnected() const {
    return camera.IsOpen();
}

std::vector<std::string> CameraGUI::detectCameras() {
    std::vector<std::string> cameraList;
    DeviceInfoList_t devices;
    CTlFactory& factory = CTlFactory::GetInstance();
    factory.EnumerateDevices(devices);

    for (const auto& device : devices) {
        cameraList.push_back(device.GetFriendlyName().c_str());
    }
    return cameraList;
}

bool CameraGUI::connectToCamera(const std::string& cameraName) {
    DeviceInfoList_t devices;
    CTlFactory& factory = CTlFactory::GetInstance();
    factory.EnumerateDevices(devices);

    for (const auto& device : devices) {
        if (std::string(device.GetFriendlyName().c_str()) == cameraName) {
            camera.Attach(factory.CreateDevice(device));
            camera.Open();
            connected = true;
            setMono8Format();
            spdlog::info("Connected to camera: {}", cameraName);
            return true;
        }
    }
    spdlog::warn("Failed to connect to camera: {}", cameraName);
    return false;
}

void CameraGUI::setMono8Format() {
    GenApi::INodeMap& nodeMap = camera.GetNodeMap();
    GenApi::CEnumerationPtr pixelFormat(nodeMap.GetNode("PixelFormat"));
    if (GenApi::IsAvailable(pixelFormat) && GenApi::IsWritable(pixelFormat)) {
        pixelFormat->FromString("Mono8");
        spdlog::info("Set pixel format to Mono8.");
    } else {
        spdlog::warn("Failed to set pixel format to Mono8.");
    }
}

void CameraGUI::disconnectCamera() {
    if (connected) {
        camera.Close();
        connected = false;
        spdlog::info("Camera disconnected.");
    }
}

cv::Mat CameraGUI::captureImage() {
    if (!camera.IsGrabbing()) {
        camera.StartGrabbing(1);  // Захватываем один кадр
    }

    CGrabResultPtr ptrGrabResult;
    camera.RetrieveResult(5000, ptrGrabResult, TimeoutHandling_ThrowException);

    if (ptrGrabResult->GrabSucceeded()) {
        cv::Mat image(ptrGrabResult->GetHeight(),
                      ptrGrabResult->GetWidth(),
                      CV_8UC1,
                      ptrGrabResult->GetBuffer());
        camera.StopGrabbing();
        return image.clone();
    } else {
        std::string errorMessage = ptrGrabResult->GetErrorDescription().c_str();
        spdlog::error("Capture error: {}", errorMessage);
        return cv::Mat();
    }
}

void CameraGUI::startGrabbing() {
    if (!camera.IsGrabbing()) {
        camera.StartGrabbing(Pylon::GrabStrategy_LatestImageOnly);
        spdlog::info("Camera started grabbing.");
    }
}

void CameraGUI::stopGrabbing() {
    if (camera.IsGrabbing()) {
        camera.StopGrabbing();
        spdlog::info("Camera stopped grabbing.");
    }
}

bool CameraGUI::isGrabbing() const {
    return camera.IsGrabbing();
}

cv::Mat CameraGUI::retrieveImage() {
    if (!camera.IsGrabbing()) {
        spdlog::warn("Camera is not grabbing. Cannot retrieve image.");
        return cv::Mat();
    }

    CGrabResultPtr ptrGrabResult;
    camera.RetrieveResult(5000, ptrGrabResult, TimeoutHandling_ThrowException);

    if (ptrGrabResult->GrabSucceeded()) {
        cv::Mat image(ptrGrabResult->GetHeight(),
                      ptrGrabResult->GetWidth(),
                      CV_8UC1,
                      ptrGrabResult->GetBuffer());
        return image.clone();
    } else {
        std::string errorMessage = ptrGrabResult->GetErrorDescription().c_str();
        spdlog::error("Capture error: {}", errorMessage);
        return cv::Mat();
    }
}

void CameraGUI::setExposure(double exposureTime) {
    if (camera.IsOpen()) {
        try {
            GenApi::CFloatPtr exposureNode(camera.GetNodeMap().GetNode("ExposureTime"));
            if (GenApi::IsAvailable(exposureNode) && GenApi::IsWritable(exposureNode)) {
                exposureNode->SetValue(exposureTime);
                spdlog::info("Exposure set to {}", exposureTime);
            } else {
                spdlog::warn("ExposureTime node not available or not writable.");
            }
        } catch (GenICam::GenericException &e) {
            spdlog::error("Failed to set exposure: {}", e.GetDescription());
        }
    } else {
        spdlog::warn("Camera is not connected. Cannot set exposure.");
    }
}

void CameraGUI::setGain(double gain) {
    if (camera.IsOpen()) {
        try {
            GenApi::CFloatPtr gainNode(camera.GetNodeMap().GetNode("Gain"));
            if (GenApi::IsAvailable(gainNode) && GenApi::IsWritable(gainNode)) {
                gainNode->SetValue(gain);
                spdlog::info("Gain set to {}", gain);
            } else {
                spdlog::warn("Gain node not available or not writable.");
            }
        } catch (GenICam::GenericException &e) {
            spdlog::error("Failed to set gain: {}", e.GetDescription());
        }
    } else {
        spdlog::warn("Camera is not connected. Cannot set gain.");
    }
}
