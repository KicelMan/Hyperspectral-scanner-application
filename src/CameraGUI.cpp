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
            // setMono8Format();
            setBayerRG8Format();
            // spdlog::info("Connected to camera: {}", cameraName);
// Set color space to Off
GenApi::CEnumerationPtr colorSpace(camera.GetNodeMap().GetNode("BslColorSpace"));
if (GenApi::IsAvailable(colorSpace) && GenApi::IsWritable(colorSpace)) {
    colorSpace->FromString("Off");
    spdlog::info("Color space set to Off.");
} else {
    spdlog::warn("Failed to set color space to Off.");
}
            GenApi::CEnumerationPtr gainAuto(camera.GetNodeMap().GetNode("GainAuto"));
            if (GenApi::IsAvailable(gainAuto) && GenApi::IsWritable(gainAuto)) {
                gainAuto->FromString("Off");
                spdlog::info("Gain auto set to Off.");
            } else {
                spdlog::warn("Failed to set gain auto to Off.");
            }
// Example of retrieving current color space value
            GenApi::CEnumerationPtr defectPixelCorrectionMode(camera.GetNodeMap().GetNode("BslDefectPixelCorrectionMode"));
            if (GenApi::IsAvailable(defectPixelCorrectionMode) && GenApi::IsWritable(defectPixelCorrectionMode)) {
                defectPixelCorrectionMode->FromString("Off");
            }

            GenApi::CBooleanPtr lightSourcePresetFeatureEnable(camera.GetNodeMap().GetNode("BslLightSourcePresetFeatureEnable"));
            if (GenApi::IsAvailable(lightSourcePresetFeatureEnable) && GenApi::IsWritable(lightSourcePresetFeatureEnable)) {
                lightSourcePresetFeatureEnable->SetValue(false);
            }

            GenApi::CEnumerationPtr balanceWhiteAuto(camera.GetNodeMap().GetNode("BalanceWhiteAuto"));
            if (GenApi::IsAvailable(balanceWhiteAuto) && GenApi::IsWritable(balanceWhiteAuto)) {
                balanceWhiteAuto->FromString("Off");
            }

         
  // Set acquisition mode to SingleFrame
    GenApi::CEnumerationPtr acquisitionMode(camera.GetNodeMap().GetNode("AcquisitionMode"));
    if (GenApi::IsAvailable(acquisitionMode) && GenApi::IsWritable(acquisitionMode)) {
        acquisitionMode->FromString("SingleFrame");
    }

    // Set trigger mode to On
    GenApi::CEnumerationPtr triggerMode(camera.GetNodeMap().GetNode("TriggerMode"));
    if (GenApi::IsAvailable(triggerMode) && GenApi::IsWritable(triggerMode)) {
        triggerMode->FromString("On");
    }

   // **Set StreamBufferHandlingMode to NewestOnly**
            GenApi::CEnumerationPtr streamBufferHandlingMode(camera.GetNodeMap().GetNode("StreamBufferHandlingMode"));
            if (GenApi::IsAvailable(streamBufferHandlingMode) && GenApi::IsWritable(streamBufferHandlingMode)) {
                streamBufferHandlingMode->FromString("NewestOnly");
                spdlog::info("StreamBufferHandlingMode set to NewestOnly.");
            } else {
                spdlog::warn("StreamBufferHandlingMode not available or not writable.");
            }


    // Set trigger source to Software
    GenApi::CEnumerationPtr triggerSource(camera.GetNodeMap().GetNode("TriggerSource"));
    if (GenApi::IsAvailable(triggerSource) && GenApi::IsWritable(triggerSource)) {
        triggerSource->FromString("Software");
    }


            return true;
        }
    }
    // spdlog::warn("Failed to connect to camera: {}", cameraName);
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
void CameraGUI::setMono12Format() {
    GenApi::INodeMap& nodeMap = camera.GetNodeMap();
    GenApi::CEnumerationPtr pixelFormat(nodeMap.GetNode("PixelFormat"));
    if (GenApi::IsAvailable(pixelFormat) && GenApi::IsWritable(pixelFormat)) {
        pixelFormat->FromString("Mono12");
        spdlog::info("Set pixel format to Mono12.");
    } else {
        spdlog::warn("Failed to set pixel format to Mono12.");
    }
}
void CameraGUI::setBayerRG8Format() {
    GenApi::INodeMap& nodeMap = camera.GetNodeMap();
    GenApi::CEnumerationPtr pixelFormat(nodeMap.GetNode("PixelFormat"));
    if (GenApi::IsAvailable(pixelFormat) && GenApi::IsWritable(pixelFormat)) {
        pixelFormat->FromString("BayerRG8");
        spdlog::info("Pixel format set to BayerRG8.");
    } else {
        spdlog::warn("Failed to set pixel format to BayerRG8.");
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
    camera.ExecuteSoftwareTrigger();

    camera.RetrieveResult(5000, ptrGrabResult, TimeoutHandling_ThrowException);

    if (ptrGrabResult->GrabSucceeded()) {
        cv::Mat image(ptrGrabResult->GetHeight(),
                      ptrGrabResult->GetWidth(),
                      CV_8UC1,
                      ptrGrabResult->GetBuffer());
        camera.StopGrabbing();

        std::vector<cv::Mat> channelss;
        cv::cvtColor(image, image, cv::COLOR_BayerRG2RGB_VNG);

        cv::split(image, channelss);
// for (size_t i = 0; i < channelss.size(); ++i) {
//     cv::imshow("Channel " + std::to_string(i), channelss[i]);
// }
// cv::waitKey(0); // Wait for a key press to close the windows
        cv::Scalar mean = cv::mean(image);

        int maxMeanChannel = 0;
        double maxMeanValue = mean[0];

        for (int i = 1; i < 3; ++i) {
            if (mean[i] > maxMeanValue) {
                maxMeanValue = mean[i];
                maxMeanChannel = i;
            }
        }

        cv::Mat singleChannelMat = channelss[maxMeanChannel];

        return singleChannelMat.clone();
    } else {
        std::string errorMessage = ptrGrabResult->GetErrorDescription().c_str();
        spdlog::error("Capture error: {}", errorMessage);
        return cv::Mat();
    }
}

// cv::Mat CameraGUI::captureImage() {
//     if (!camera.IsGrabbing()) {
//         camera.StartGrabbing(1);  // Захватываем один кадр
//     }

//     CGrabResultPtr ptrGrabResult;
//     camera.ExecuteSoftwareTrigger();

//     // double a = getExposure();
//     camera.RetrieveResult(5000, ptrGrabResult, TimeoutHandling_ThrowException);

//         spdlog::info("Pixel type: " + std::string(1, static_cast<char>(ptrGrabResult->GetPixelType())));
//     if (ptrGrabResult->GrabSucceeded()) {
//         cv::Mat image(ptrGrabResult->GetHeight(),
//                       ptrGrabResult->GetWidth(),
//                       CV_8UC2,
//                       ptrGrabResult->GetBuffer());
//         camera.StopGrabbing();
//         std::vector<cv::Mat> channels;
//         cv::split(image, channels);
//         // cv::Scalar mean = cv::mean(image.clone());
//         cv::Scalar mean = {};
//         // spdlog::info("Mean values: B={}, G={}, R={}", mean[0], mean[1], mean[2]);

//     // Convert the image to a single channel (grayscale) CV_8UC1 Mat from the channel with the highest mean
//     int maxMeanChannel = 0;
//     double maxMeanValue = mean[0];

//     for (int i = 1; i < 3; ++i) {
//         if (mean[i] > maxMeanValue) {
//             maxMeanValue = mean[i];
//             maxMeanChannel = i;
//         }
//     }

//     std::vector<cv::Mat> channelss;
//     cv::split(image, channels);
//     cv::Mat singleChannelMat = channels[maxMeanChannel].clone();


//         return singleChannelMat.clone();
//     } else {
//         std::string errorMessage = ptrGrabResult->GetErrorDescription().c_str();
//         spdlog::error("Capture error: {}", errorMessage);
//         return cv::Mat();
//     }
// }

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
                      CV_8UC3,
                      ptrGrabResult->GetBuffer());
        cv::Scalar mean = cv::mean(image);
        spdlog::info("Mean values: B={}, G={}, R={}", mean[0], mean[1], mean[2]);

    // Convert the image to a single channel (grayscale) CV_8UC1 Mat from the channel with the highest mean
    int maxMeanChannel = 0;
    double maxMeanValue = mean[0];

    for (int i = 1; i < 3; ++i) {
        if (mean[i] > maxMeanValue) {
            maxMeanValue = mean[i];
            maxMeanChannel = i;
        }
    }

    std::vector<cv::Mat> channels;
    cv::split(image, channels);
    cv::Mat singleChannelMat = channels[maxMeanChannel].clone();


        return singleChannelMat.clone();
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

double CameraGUI::getExposure()  {
    if (camera.IsOpen()) {
        try {
            GenApi::CFloatPtr exposureNode(camera.GetNodeMap().GetNode("ExposureTime"));
            if (GenApi::IsAvailable(exposureNode)) {
                return exposureNode->GetValue();
            }
        } catch (GenICam::GenericException &e) {
            spdlog::error("Failed to get exposure: {}", e.GetDescription());
        }
    }
    return 0.0;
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
