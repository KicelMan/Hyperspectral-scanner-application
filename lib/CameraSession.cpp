#include "camera/playerone/CameraSession.h"
#include <chrono>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <thread>
#include "opencv2/opencv.hpp"


namespace {
constexpr auto kPollInterval = std::chrono::milliseconds{5};
constexpr auto kReadyTimeout = std::chrono::seconds{2};

[[noreturn]] void fail(const std::string& msg) {
    throw std::runtime_error("CameraSession: " + msg);
}
}

CameraSession::CameraSession(int cameraId) {
    attach(cameraId);
}

void CameraSession::attach(int cameraId) {
    shutdown();
    cameraId_ = cameraId;
    camera_.setCameraID(cameraId_);
}

void CameraSession::connect() {
    if (cameraId_ < 0) fail("camera id not set");
    if (!camera_.openCamera()) fail("openCamera failed");
    if (!camera_.initCamera()) fail("initCamera failed");
    connected_ = true;
}

void CameraSession::configure(const CameraSettings& cfg) {
    ensureConnected();
    settings_ = cfg;

    if (!camera_.setROIArea({cfg.startX, cfg.startY, cfg.width, cfg.height}))
        fail("setROIArea failed");

    if (!camera_.setImageFormat(cfg.format))
        fail("setImageFormat failed");

    if (!camera_.setExposure(cfg.exposureUs, false))
        fail("setExposure failed");

    if (!camera_.setGain(cfg.gain, false))
        fail("setGain failed");
}

std::vector<std::uint8_t> CameraSession::captureFrame() {
    ensureConnected();
    const std::size_t bufferSize = static_cast<std::size_t>(settings_.width)
                                 * static_cast<std::size_t>(settings_.height);
    std::vector<std::uint8_t> buffer(bufferSize);

    if (!camera_.startExposure())
        fail("startExposure failed");

    auto start = std::chrono::steady_clock::now();
    while (!camera_.isImgDataAvailable()) {
        if (std::chrono::steady_clock::now() - start > kReadyTimeout) {
            camera_.stopExposure();
            fail("image timeout");
        }
        std::this_thread::sleep_for(kPollInterval);
    }

    if (!camera_.getImageData(buffer.data(), static_cast<unsigned long>(buffer.size()))) {
        camera_.stopExposure();
        fail("getImageData failed");
    }

    if (!camera_.stopExposure())
        std::cerr << "[warn] stopExposure failed\n";

    return buffer;
}

void CameraSession::captureToFile(const std::string& path)
{
    const auto& cfg = settings();

    int width  = cfg.width;
    int height = cfg.height;

    int bytesPerPixel = 1;
    if (cfg.format == POACamera::RAW16)  bytesPerPixel = 2;
    if (cfg.format == POACamera::RGB888) bytesPerPixel = 3;

    const size_t bufferSize = size_t(width) * height * bytesPerPixel;
    std::vector<unsigned char> buf(bufferSize);

    if (!camera_.getImageData(buf.data(), bufferSize))
        throw std::runtime_error("Failed to capture frame");

    cv::Mat image;

    switch (cfg.format)
    {
    case POACamera::RAW8:
    case POACamera::MONO8:
        image = cv::Mat(height, width, CV_8UC1, buf.data()).clone();
        break;

    case POACamera::RAW16:
        image = cv::Mat(height, width, CV_16UC1, buf.data()).clone();
        break;

    case POACamera::RGB888:
        image = cv::Mat(height, width, CV_8UC3, buf.data()).clone();
        cv::cvtColor(image, image, cv::COLOR_RGB2BGR);
        break;

    default:
        throw std::runtime_error("Unsupported image format");
    }

    // Создаём папку если нет
    fs::create_directories(fs::path(path).parent_path());

    // Сохраняем в PNG/JPG/TIFF по расширению файла
    if (!cv::imwrite(path, image))
        throw std::runtime_error("Failed to save: " + path);
}

void CameraSession::shutdown() {
    if (connected_) {
        camera_.stopExposure();
        camera_.closeCamera();
    }
    connected_ = false;
}

void CameraSession::ensureConnected() const {
    if (!connected_) fail("camera not connected");
}
