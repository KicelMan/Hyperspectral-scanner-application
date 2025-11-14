#include "hyperspectral/pipeline/AcquisitionPipeline.hpp"

#include <iostream>
#include <utility>

namespace hyperspectral::pipeline {

AcquisitionPipeline::AcquisitionPipeline(
    std::shared_ptr<hyperspectral::devices::ICamera> camera,
    std::shared_ptr<hyperspectral::devices::ILedController> ledController)
    : m_camera(std::move(camera)),
      m_ledController(std::move(ledController)) {
}

bool AcquisitionPipeline::initialize() {
    if (!m_ledController) {
        std::cout << "AcquisitionPipeline: LED controller is not set" << std::endl;
        return false;
    }
    if (!m_camera) {
        std::cout << "AcquisitionPipeline: camera is not set" << std::endl;
        return false;
    }

    const bool ledOk = m_ledController->connect();
    const bool camOk = m_camera->open();

    if (!ledOk || !camOk) {
        std::cout << "AcquisitionPipeline: initialization failed" << std::endl;
        return false;
    }

    return true;
}

hyperspectral::core::HyperCube AcquisitionPipeline::runSingleAcquisition(
    const hyperspectral::core::AcquisitionSettings& settings) {
    if (!m_camera || !m_ledController) {
        std::cout << "AcquisitionPipeline: cannot run acquisition, devices are not set" << std::endl;
        return hyperspectral::core::HyperCube();
    }

    if (!m_ledController->isConnected()) {
        if (!m_ledController->connect()) {
            std::cout << "AcquisitionPipeline: failed to connect LED controller" << std::endl;
            return hyperspectral::core::HyperCube();
        }
    }

    if (!m_camera->isOpen()) {
        if (!m_camera->open()) {
            std::cout << "AcquisitionPipeline: failed to open camera" << std::endl;
            return hyperspectral::core::HyperCube();
        }
    }

    if (!m_camera->startAcquisition()) {
        std::cout << "AcquisitionPipeline: failed to start acquisition" << std::endl;
        return hyperspectral::core::HyperCube();
    }

    for (std::uint32_t channel : settings.ledChannelSequence) {
        const double intensity = 1.0;
        m_ledController->setChannelIntensity(
            static_cast<std::size_t>(channel),
            intensity);
    }

    hyperspectral::core::HyperCube cube = m_camera->capture(settings);

    m_ledController->switchOffAll();
    m_camera->stopAcquisition();

    return cube;
}

} // namespace hyperspectral::pipeline
