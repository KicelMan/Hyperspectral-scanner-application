#ifndef HYPERSPECTRAL_PIPELINE_ACQUISITIONPIPELINE_HPP
#define HYPERSPECTRAL_PIPELINE_ACQUISITIONPIPELINE_HPP

#include <memory>
#include <vector>

#include "hyperspectral/core/AcquisitionSettings.hpp"
#include "hyperspectral/core/HyperCube.hpp"
#include "hyperspectral/devices/ICamera.hpp"
#include "hyperspectral/devices/ILedController.hpp"

namespace hyperspectral::pipeline {

class AcquisitionPipeline {
public:
    AcquisitionPipeline(std::shared_ptr<hyperspectral::devices::ICamera> camera,
                        std::shared_ptr<hyperspectral::devices::ILedController> ledController);

    [[nodiscard]] bool initialize();

    [[nodiscard]] hyperspectral::core::HyperCube runSingleAcquisition(
        const hyperspectral::core::AcquisitionSettings& settings);

private:
    std::shared_ptr<hyperspectral::devices::ICamera> m_camera;
    std::shared_ptr<hyperspectral::devices::ILedController> m_ledController;
};

} // namespace hyperspectral::pipeline

#endif
