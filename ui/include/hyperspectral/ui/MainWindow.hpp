#ifndef HYPERSPECTRAL_UI_MAINWINDOW_HPP
#define HYPERSPECTRAL_UI_MAINWINDOW_HPP

#include <memory>

#include <QMainWindow>

#include "hyperspectral/core/AcquisitionSettings.hpp"
#include "hyperspectral/pipeline/AcquisitionPipeline.hpp"

namespace hyperspectral::ui {

class MainWindow : public QMainWindow {
public:
    MainWindow(QWidget* parent,
               std::shared_ptr<hyperspectral::pipeline::AcquisitionPipeline> pipeline);

private:
    std::shared_ptr<hyperspectral::pipeline::AcquisitionPipeline> m_pipeline;

    void createSimpleUi();
    void runDummyAcquisition();
};

} // namespace hyperspectral::ui

#endif
