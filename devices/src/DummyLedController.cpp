#include "hyperspectral/devices/DummyLedController.hpp"

#include <iostream>

namespace hyperspectral::devices {

DummyLedController::DummyLedController()
    : m_isConnected(false) {
}

bool DummyLedController::connect() {
    if (!m_isConnected) {
        std::cout << "DummyLedController: connect()" << std::endl;
        m_isConnected = true;
    }
    return m_isConnected;
}

void DummyLedController::disconnect() {
    if (m_isConnected) {
        std::cout << "DummyLedController: disconnect()" << std::endl;
        m_isConnected = false;
    }
}

bool DummyLedController::isConnected() const {
    return m_isConnected;
}

bool DummyLedController::setChannelIntensity(std::size_t channelIndex,
                                             double intensity) {
    if (!m_isConnected) {
        std::cout << "DummyLedController: cannot set intensity, controller is not connected" << std::endl;
        return false;
    }

    if (intensity < 0.0) {
        intensity = 0.0;
    }
    if (intensity > 1.0) {
        intensity = 1.0;
    }

    std::cout << "DummyLedController: setChannelIntensity(channel="
              << channelIndex << ", intensity=" << intensity << ")" << std::endl;

    return true;
}

bool DummyLedController::switchOffAll() {
    if (!m_isConnected) {
        std::cout << "DummyLedController: cannot switch off, controller is not connected" << std::endl;
        return false;
    }

    std::cout << "DummyLedController: switchOffAll()" << std::endl;
    return true;
}

} // namespace hyperspectral::devices
