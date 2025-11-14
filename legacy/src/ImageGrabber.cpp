#include "ImageGrabber.h"
#include <QThread>
#include <spdlog/spdlog.h>

ImageGrabber::ImageGrabber(CameraGUI* camera, QObject* parent)
    : QThread(parent), cameraGUI(camera), running(true)
{
}

void ImageGrabber::run() {
    const unsigned long desiredFrameIntervalMs = 33; // ~30 fps
    while (running.load()) {
        if (cameraGUI->isGrabbing()) {
            cv::Mat frame = cameraGUI->retrieveImage();
            if (!frame.empty()) {
                emit frameCaptured(frame);
            } else {
                spdlog::warn("Empty frame captured.");
            }
        }

        QThread::msleep(desiredFrameIntervalMs);
    }
}

void ImageGrabber::stop() {
    running.store(false);
}
