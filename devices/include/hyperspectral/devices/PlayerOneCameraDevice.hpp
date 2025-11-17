#ifndef HYPERSPECTRAL_DEVICES_PLAYERONECAMERADEVICE_HPP
#define HYPERSPECTRAL_DEVICES_PLAYERONECAMERADEVICE_HPP

#include <opencv2/core.hpp>
#include <string>
#include <vector>
#include <stdexcept>

extern "C" {
#include "PlayerOneCamera.h"
}

namespace hyperspectral::devices {

class PlayerOneCameraDevice
{
public:
    explicit PlayerOneCameraDevice(int cameraIndex);
    ~PlayerOneCameraDevice();

    // Статические утилиты для перечисления камер
    static int getCameraCount();
    static std::vector<std::string> getCameraNames();

    // Управление подключением
    void connect();
    void disconnect();
    [[nodiscard]] bool isConnected() const;

    // Параметры камеры
    void setExposure(long exposureUs);
    void setGain(long gain);
    void setImageFormat(POAImgFormat fmt);
    void setROI(int startX, int startY, int width, int height);

    // Одиночный кадр -> cv::Mat
    cv::Mat captureFrame();

private:
    static void check(POAErrors err, const std::string& msg);

    int         cameraIndex_;
    int         cameraId_;
    bool        connected_;
    int         width_;
    int         height_;
    POAImgFormat format_;
};

} // namespace hyperspectral::devices

#endif // HYPERSPECTRAL_DEVICES_PLAYERONECAMERADEVICE_HPP
