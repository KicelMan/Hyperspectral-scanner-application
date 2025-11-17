// #include "hyperspectral/ui/PlayerOneQtWorker.hpp"

// PlayerOneQtWorker::PlayerOneQtWorker(int cameraIndex, QObject* parent)
//     : QObject(parent),
//       running(true),
//       needCapture(false),
//       camera(cameraIndex)
// {
//     camera.connect();

//     workerThread = std::thread(&PlayerOneQtWorker::loop, this);
// }

// PlayerOneQtWorker::~PlayerOneQtWorker()
// {
//     running = false;
//     cv.notify_all();

//     if(workerThread.joinable())
//         workerThread.join();
// }

// void PlayerOneQtWorker::requestCapture()
// {
//     {
//         std::lock_guard<std::mutex> lock(mtx);
//         needCapture = true;
//     }
//     cv.notify_all();
// }

// void PlayerOneQtWorker::loop()
// {
//     while(running)
//     {
//         std::unique_lock<std::mutex> lock(mtx);
//         cv.wait(lock, [&]{ return needCapture || !running; });

//         if(!running)
//             break;

//         needCapture = false;
//         lock.unlock();

//         try
//         {
//             cv::Mat frame = camera.captureFrame();
//             emit frameReady(frame);
//         }
//         catch(const std::exception& e)
//         {
//             emit errorOccured(QString::fromStdString(e.what()));
//         }
//     }
// }



#include "hyperspectral/ui/PlayerOneQtWorker.hpp"

#include <exception>
#include <QString>

PlayerOneQtWorker::PlayerOneQtWorker(int cameraIndex, QObject* parent)
    : QObject(parent),
      workerThread(),
      running(true),
      needCapture(false),
      mtx(),
      cv(),
      camera(cameraIndex)
{
    camera.connect();
    workerThread = std::thread(&PlayerOneQtWorker::loop, this);
}

PlayerOneQtWorker::~PlayerOneQtWorker()
{
    running = false;
    cv.notify_all();

    if (workerThread.joinable()) {
        workerThread.join();
    }
}

void PlayerOneQtWorker::requestCapture()
{
    {
        std::lock_guard<std::mutex> lock(mtx);
        needCapture = true;
    }
    cv.notify_all();
}

void PlayerOneQtWorker::loop()
{
    while (running) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [&] { return needCapture || !running; });

        if (!running) {
            break;
        }

        needCapture = false;
        lock.unlock();

        try {
            cv::Mat frame = camera.captureFrame();
            emit frameReady(frame);
        } catch (const std::exception& e) {
            emit errorOccured(QString::fromStdString(e.what()));
        }
    }
}
