// #include <chrono>
// #include <thread>
// #include <iostream>

// #include "hyperspectral/devices/PlayerOneCameraDevice.hpp"

// namespace hyperspectral::devices {


//     hyperspectral::core::HyperCube PlayerOneCameraDevice::capture(
//     const hyperspectral::core::AcquisitionSettings& settings)
// {
//     cv::Mat img = captureFrame(); // получаем кадр

//     hyperspectral::core::HyperCube cube(
//         img.cols,
//         img.rows,
//         1); // один слой

//     for (int y = 0; y < img.rows; ++y)
//     {
//         for (int x = 0; x < img.cols; ++x)
//         {
//             float value = 0.0f;

//             if (img.type() == CV_8UC1)
//                 value = img.at<uint8_t>(y, x) / 255.0f;

//             else if (img.type() == CV_16UC1)
//                 value = img.at<uint16_t>(y, x) / 65535.0f;

//             else if (img.type() == CV_8UC3)
//                 value = img.at<cv::Vec3b>(y, x)[0] / 255.0f;

//             cube.set(x, y, 0, value);
//         }
//     }

//     return cube;
// }


//     bool PlayerOneCameraDevice::open()
// {
//     connect();
//     return connected_;
// }

// void PlayerOneCameraDevice::close()
// {
//     disconnect();
// }

// bool PlayerOneCameraDevice::isOpen() const
// {
//     return connected_;
// }

// bool PlayerOneCameraDevice::startAcquisition()
// {
//     // Эта камера работает кадр-за-кадром.
//     // Для корректности интерфейса делаем пустую реализацию.
//     return true;
// }

// void PlayerOneCameraDevice::stopAcquisition()
// {
//     // Эта камера не использует постоянную экспозицию.
// }



// PlayerOneCameraDevice::PlayerOneCameraDevice(int cameraIndex)
//     : cameraIndex_(cameraIndex),
//       cameraId_(-1),
//       connected_(false),
//       width_(0),
//       height_(0),
//       format_(POA_RAW8)
// {
// }

// PlayerOneCameraDevice::~PlayerOneCameraDevice()
// {
//     disconnect();
// }

// void PlayerOneCameraDevice::check(POAErrors err, const std::string& msg)
// {
//     if (err != POA_OK)
//         throw std::runtime_error(msg + ": " + POAGetErrorString(err));
// }

// int PlayerOneCameraDevice::getCameraCount()
// {
//     return POAGetCameraCount();
// }

// std::vector<std::string> PlayerOneCameraDevice::getCameraNames()
// {
//     std::vector<std::string> names;
//     int count = POAGetCameraCount();

//     for (int i = 0; i < count; i++)
//     {
//         POACameraProperties p{};
//         if (POAGetCameraProperties(i, &p) == POA_OK)
//             names.emplace_back(p.cameraModelName);
//     }
//     return names;
// }

// void PlayerOneCameraDevice::connect()
// {
//     if (connected_)
//         return;

//     POACameraProperties props{};
//     check(POAGetCameraProperties(cameraIndex_, &props),
//           "POAGetCameraProperties failed");

//     cameraId_ = props.cameraID;

//     check(POAOpenCamera(cameraId_), "POAOpenCamera failed");
//     check(POAInitCamera(cameraId_), "POAInitCamera failed");

//     check(POASetImageFormat(cameraId_, format_), "POASetImageFormat failed");
//     check(POAGetImageSize(cameraId_, &width_, &height_), "POAGetImageSize failed");

//     connected_ = true;
// }

// void PlayerOneCameraDevice::disconnect()
// {
//     if (!connected_)
//         return;

//     POAStopExposure(cameraId_);
//     POACloseCamera(cameraId_);
//     connected_ = false;
// }

// bool PlayerOneCameraDevice::isConnected() const
// {
//     return connected_;
// }

// void PlayerOneCameraDevice::setExposure(long exposureUs)
// {
//     POAConfigValue v;
//     v.intValue = exposureUs;
//     check(POASetConfig(cameraId_, POA_EXPOSURE, v, POA_FALSE),
//           "POASetConfig(EXPOSURE) failed");
// }

// void PlayerOneCameraDevice::setGain(long gain)
// {
//     POAConfigValue v;
//     v.intValue = gain;
//     check(POASetConfig(cameraId_, POA_GAIN, v, POA_FALSE),
//           "POASetConfig(GAIN) failed");
// }

// void PlayerOneCameraDevice::setImageFormat(POAImgFormat fmt)
// {
//     format_ = fmt;
//     check(POASetImageFormat(cameraId_, fmt), "POASetImageFormat failed");
// }

// void PlayerOneCameraDevice::setROI(int startX, int startY, int width, int height)
// {
//     POACameraState st{};
//     POAGetCameraState(cameraId_, &st);
//     if (st == STATE_EXPOSING)
//         POAStopExposure(cameraId_);

//     check(POASetImageSize(cameraId_, width, height),
//           "POASetImageSize failed");

//     check(POASetImageStartPos(cameraId_, startX, startY),
//           "POASetImageStartPos failed");

//     check(POAGetImageSize(cameraId_, &width_, &height_),
//           "POAGetImageSize failed");
// }

// cv::Mat PlayerOneCameraDevice::captureFrame()
// {
//     if (!connected_)
//         throw std::runtime_error("Camera not connected");

//     check(POAStartExposure(cameraId_, POA_TRUE),
//           "POAStartExposure failed");

//     auto start = std::chrono::steady_clock::now();

//     while (true)
//     {
//         POABool ready = POA_FALSE;
//         check(POAImageReady(cameraId_, &ready),
//               "POAImageReady failed");

//         if (ready == POA_TRUE)
//             break;

//         if (std::chrono::steady_clock::now() - start > std::chrono::seconds(5))
//         {
//             POAStopExposure(cameraId_);
//             throw std::runtime_error("Exposure timeout");
//         }
//         std::this_thread::sleep_for(std::chrono::milliseconds(5));
//     }

//     long bufSize = width_ * height_;
//     if (format_ == POA_RAW16) bufSize *= 2;
//     if (format_ == POA_RGB24) bufSize *= 3;

//     std::vector<unsigned char> buffer(bufSize);

//     check(POAGetImageData(cameraId_, buffer.data(), bufSize, 2000),
//           "POAGetImageData failed");

//     cv::Mat img;

//     switch (format_)
//     {
//         case POA_RAW8:
//         case POA_MONO8:
//             img = cv::Mat(height_, width_, CV_8UC1, buffer.data()).clone();
//             break;

//         case POA_RAW16:
//             img = cv::Mat(height_, width_, CV_16UC1, buffer.data()).clone();
//             break;

//         case POA_RGB24:
//             img = cv::Mat(height_, width_, CV_8UC3, buffer.data()).clone();
//             cv::cvtColor(img, img, cv::COLOR_RGB2BGR);
//             break;

//         default:
//             throw std::runtime_error("Unsupported format");
//     }

//     return img;
// }

// } 

#include <chrono>
#include <thread>
#include <vector>

#include <opencv2/imgproc.hpp>

#include "hyperspectral/devices/PlayerOneCameraDevice.hpp"

namespace hyperspectral::devices {

PlayerOneCameraDevice::PlayerOneCameraDevice(int cameraIndex)
    : cameraIndex_(cameraIndex),
      cameraId_(-1),
      connected_(false),
      width_(0),
      height_(0),
      format_(POA_RAW8)
{
}

PlayerOneCameraDevice::~PlayerOneCameraDevice()
{
    disconnect();
}

void PlayerOneCameraDevice::check(POAErrors err, const std::string& msg)
{
    if (err != POA_OK) {
        throw std::runtime_error(msg + ": " + POAGetErrorString(err));
    }
}

int PlayerOneCameraDevice::getCameraCount()
{
    return POAGetCameraCount();
}

std::vector<std::string> PlayerOneCameraDevice::getCameraNames()
{
    std::vector<std::string> names;
    const int count = POAGetCameraCount();

    for (int i = 0; i < count; ++i) {
        POACameraProperties prop{};
        if (POAGetCameraProperties(i, &prop) == POA_OK) {
            names.emplace_back(prop.cameraModelName);
        }
    }

    return names;
}

void PlayerOneCameraDevice::connect()
{
    int count = POAGetCameraCount();

    if (count <= 0) {
        throw std::runtime_error("No Player One cameras detected");
    }

    if (cameraIndex_ < 0 || cameraIndex_ >= count) {
        throw std::runtime_error(
            "Invalid camera index " + std::to_string(cameraIndex_) +
            ", available cameras: " + std::to_string(count)
        );
    }

    POACameraProperties props{};
    check(POAGetCameraProperties(cameraIndex_, &props),
          "POAGetCameraProperties failed");

    cameraId_ = props.cameraID;

    check(POAOpenCamera(cameraId_), "POAOpenCamera failed");
    check(POAInitCamera(cameraId_), "POAInitCamera failed");

    check(POASetImageFormat(cameraId_, format_), "POASetImageFormat failed");
    check(POAGetImageSize(cameraId_, &width_, &height_), "POAGetImageSize failed");

    connected_ = true;
}

void PlayerOneCameraDevice::disconnect()
{
    if (!connected_) {
        return;
    }

    POAStopExposure(cameraId_);
    POACloseCamera(cameraId_);
    connected_ = false;
}

bool PlayerOneCameraDevice::isConnected() const
{
    return connected_;
}

void PlayerOneCameraDevice::setExposure(long exposureUs)
{
    POAConfigValue v{};
    v.intValue = exposureUs;
    check(POASetConfig(cameraId_, POA_EXPOSURE, v, POA_FALSE),
          "POASetConfig(EXPOSURE) failed");
}

void PlayerOneCameraDevice::setGain(long gain)
{
    POAConfigValue v{};
    v.intValue = gain;
    check(POASetConfig(cameraId_, POA_GAIN, v, POA_FALSE),
          "POASetConfig(GAIN) failed");
}

void PlayerOneCameraDevice::setImageFormat(POAImgFormat fmt)
{
    format_ = fmt;
    check(POASetImageFormat(cameraId_, fmt), "POASetImageFormat failed");
}

void PlayerOneCameraDevice::setROI(int startX, int startY, int width, int height)
{
    POACameraState st{};
    POAGetCameraState(cameraId_, &st);
    if (st == STATE_EXPOSING) {
        POAStopExposure(cameraId_);
    }

    check(POASetImageSize(cameraId_, width, height),
          "POASetImageSize failed");

    check(POASetImageStartPos(cameraId_, startX, startY),
          "POASetImageStartPos failed");

    check(POAGetImageSize(cameraId_, &width_, &height_),
          "POAGetImageSize failed");
}

cv::Mat PlayerOneCameraDevice::captureFrame()
{
    if (!connected_) {
        throw std::runtime_error("Camera not connected");
    }

    check(POAStartExposure(cameraId_, POA_TRUE), "POAStartExposure failed");

    const auto start = std::chrono::steady_clock::now();
    while (true) {
        POABool ready = POA_FALSE;
        check(POAImageReady(cameraId_, &ready), "POAImageReady failed");

        if (ready == POA_TRUE) {
            break;
        }

        if (std::chrono::steady_clock::now() - start > std::chrono::seconds(5)) {
            POAStopExposure(cameraId_);
            throw std::runtime_error("Exposure timeout");
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }

    long bufSize = width_ * height_;
    if (format_ == POA_RAW16) bufSize *= 2;
    if (format_ == POA_RGB24) bufSize *= 3;

    std::vector<unsigned char> buffer(static_cast<std::size_t>(bufSize));

    check(POAGetImageData(cameraId_, buffer.data(), bufSize, 2000),
          "POAGetImageData failed");

    cv::Mat img;

    switch (format_) {
    case POA_RAW8:
    case POA_MONO8:
        img = cv::Mat(height_, width_, CV_8UC1, buffer.data()).clone();
        break;
    case POA_RAW16:
        img = cv::Mat(height_, width_, CV_16UC1, buffer.data()).clone();
        break;
    case POA_RGB24:
        img = cv::Mat(height_, width_, CV_8UC3, buffer.data()).clone();
        cv::cvtColor(img, img, cv::COLOR_RGB2BGR);
        break;
    default:
        throw std::runtime_error("Unsupported format");
    }

    return img;
}

} // namespace hyperspectral::devices
