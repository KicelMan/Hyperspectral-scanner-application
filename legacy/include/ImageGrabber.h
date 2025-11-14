#ifndef IMAGEGRABBER_H
#define IMAGEGRABBER_H

#include <QObject>
#include <QThread>
#include "CameraGUI.h"
#include <atomic>

class ImageGrabber : public QThread {
    Q_OBJECT
public:
    ImageGrabber(CameraGUI* camera, QObject* parent = nullptr);
    void run() override;
    void stop();
    
signals:
    void frameCaptured(const cv::Mat& frame);

private:
    CameraGUI* cameraGUI;
    std::atomic<bool> running;
};

#endif // IMAGEGRABBER_H
