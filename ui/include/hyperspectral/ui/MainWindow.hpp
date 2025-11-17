// #ifndef MAINWINDOW_HPP
// #define MAINWINDOW_HPP

// #include <QMainWindow>
// #include <memory>
// #include <opencv2/opencv.hpp>

// #include "hyperspectral/pipeline/AcquisitionPipeline.hpp"
// #include "hyperspectral/core/AcquisitionSettings.hpp"
// #include "hyperspectral/core/HyperCube.hpp"
// #include "hyperspectral/ui/PlayerOneQtWorker.hpp"

// namespace hyperspectral::ui {

// class MainWindow : public QMainWindow
// {
//     Q_OBJECT

// public:
//     explicit MainWindow(
//         QWidget* parent,
//         std::shared_ptr<hyperspectral::pipeline::AcquisitionPipeline> pipeline);

// private slots:
//     void onFrameReady(const cv::Mat& frame);
//     void onError(const QString& message);

// private:
//     void createSimpleUi();
//     void runDummyAcquisition();

//     std::shared_ptr<hyperspectral::pipeline::AcquisitionPipeline> m_pipeline;
//     PlayerOneQtWorker* worker;
// };

// } // namespace hyperspectral::ui

// #endif



#ifndef HYPERSPECTRAL_UI_MAINWINDOW_HPP
#define HYPERSPECTRAL_UI_MAINWINDOW_HPP

#include <memory>

#include <QMainWindow>
#include <QString>
#include <opencv2/core.hpp>

#include "hyperspectral/pipeline/AcquisitionPipeline.hpp"

class PlayerOneQtWorker;

namespace hyperspectral::ui {

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(
        QWidget* parent,
        std::shared_ptr<hyperspectral::pipeline::AcquisitionPipeline> pipeline);

private slots:
    void onFrameReady(const cv::Mat& frame);
    void onError(const QString& message);

private:
    void createSimpleUi();
    void runDummyAcquisition();

    std::shared_ptr<hyperspectral::pipeline::AcquisitionPipeline> m_pipeline;
    PlayerOneQtWorker* m_worker;
};

} // namespace hyperspectral::ui

#endif // HYPERSPECTRAL_UI_MAINWINDOW_HPP
