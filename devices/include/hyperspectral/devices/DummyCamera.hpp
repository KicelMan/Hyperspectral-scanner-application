#ifndef HYPERSPECTRAL_DEVICES_DUMMYCAMERA_HPP
#define HYPERSPECTRAL_DEVICES_DUMMYCAMERA_HPP

#include "hyperspectral/devices/ICamera.hpp"

namespace hyperspectral::devices {

class DummyCamera : public ICamera {
public:
    DummyCamera();

    bool open() override;
    void close() override;
    [[nodiscard]] bool isOpen() const override;

    bool startAcquisition() override;
    void stopAcquisition() override;

    [[nodiscard]] hyperspectral::core::HyperCube capture(
        const hyperspectral::core::AcquisitionSettings& settings) override;

private:
    bool m_isOpen;
    bool m_isAcquiring;
};

} // namespace hyperspectral::devices

#endif
