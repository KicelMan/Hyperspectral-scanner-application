// #ifndef PLAYERONEQTWORKER_HPP
// #define PLAYERONEQTWORKER_HPP

// #include <QObject>
// #include <thread>
// #include <atomic>
// #include <mutex>
// #include <condition_variable>

// #include <opencv2/opencv.hpp>
// #include "hyperspectral/devices/PlayerOneCameraDevice.hpp"

// class PlayerOneQtWorker : public QObject
// {
//     Q_OBJECT

// public:
//     explicit PlayerOneQtWorker(int cameraIndex, QObject* parent = nullptr);
//     ~PlayerOneQtWorker();

// public slots:
//     void requestCapture();

// signals:
//     void frameReady(const cv::Mat& frame);
//     void errorOccured(const QString& message);

// private:
//     void loop();

// private:
//     std::thread workerThread;
//     std::atomic<bool> running;
//     bool needCapture;
//     std::mutex mtx;
//     std::condition_variable cv;

//     hyperspectral::devices::PlayerOneCameraDevice camera;
// };

// #endif



#ifndef PLAYERONEQTWORKER_HPP
#define PLAYERONEQTWORKER_HPP

#include <QObject>
#include <thread>
#include <atomic>
#include <mutex>
#include <condition_variable>

#include <opencv2/core.hpp>
#include "hyperspectral/devices/PlayerOneCameraDevice.hpp"

class PlayerOneQtWorker : public QObject
{
    Q_OBJECT

public:
    explicit PlayerOneQtWorker(int cameraIndex, QObject* parent = nullptr);
    ~PlayerOneQtWorker();

public slots:
    void requestCapture();

signals:
    void frameReady(const cv::Mat& frame);
    void errorOccured(const QString& message);

private:
    void loop();

    std::thread              workerThread;
    std::atomic<bool>        running;
    bool                     needCapture;
    std::mutex               mtx;
    std::condition_variable  cv;
    hyperspectral::devices::PlayerOneCameraDevice camera;
};

#endif // PLAYERONEQTWORKER_HPP
