#include "hyperspectral/devices/DummyCamera.hpp"

#include <iostream>

namespace hyperspectral::devices {

DummyCamera::DummyCamera()
    : m_isOpen(false),
      m_isAcquiring(false) {
}

bool DummyCamera::open() {
    if (!m_isOpen) {
        std::cout << "DummyCamera: open()" << std::endl;
        m_isOpen = true;
    }
    return m_isOpen;
}

void DummyCamera::close() {
    if (m_isOpen) {
        std::cout << "DummyCamera: close()" << std::endl;
        m_isOpen = false;
        m_isAcquiring = false;
    }
}

bool DummyCamera::isOpen() const {
    return m_isOpen;
}

bool DummyCamera::startAcquisition() {
    if (!m_isOpen) {
        std::cout << "DummyCamera: cannot start acquisition, camera is not open" << std::endl;
        return false;
    }
    if (!m_isAcquiring) {
        std::cout << "DummyCamera: startAcquisition()" << std::endl;
        m_isAcquiring = true;
    }
    return m_isAcquiring;
}

void DummyCamera::stopAcquisition() {
    if (m_isAcquiring) {
        std::cout << "DummyCamera: stopAcquisition()" << std::endl;
        m_isAcquiring = false;
    }
}

hyperspectral::core::HyperCube DummyCamera::capture(
    const hyperspectral::core::AcquisitionSettings& settings) {
    if (!m_isOpen || !m_isAcquiring) {
        std::cout << "DummyCamera: capture() called while camera is not ready" << std::endl;
    }

    hyperspectral::core::HyperCube cube(
        settings.width,
        settings.height,
        settings.bands);

    if (cube.isEmpty()) {
        return cube;
    }

    for (std::uint32_t band = 0; band < settings.bands; ++band) {
        for (std::uint32_t y = 0; y < settings.height; ++y) {
            for (std::uint32_t x = 0; x < settings.width; ++x) {
                const float value =
                    static_cast<float>((x + y + band) % 256) / 255.0f;
                cube.set(x, y, band, value);
            }
        }
    }

    std::cout << "DummyCamera: generated synthetic HyperCube "
              << settings.width << "x"
              << settings.height << "x"
              << settings.bands << std::endl;

    return cube;
}

} // namespace hyperspectral::devices
