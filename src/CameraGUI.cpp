#include "CameraGUI.h"
#include <stdexcept>
#include <iostream>

CameraGUI::CameraGUI() : connected(false) {
    PylonInitialize(); // Инициализация Pylon SDK
}

CameraGUI::~CameraGUI() {
    if (connected) {
        camera.Close();
    }
    PylonTerminate(); // Завершение работы Pylon SDK
}
std::vector<std::string> CameraGUI::detectCameras() {
    std::vector<std::string> cameraList;
    DeviceInfoList_t devices;
    CTlFactory& factory = CTlFactory::GetInstance();

    // Получение списка доступных устройств
    factory.EnumerateDevices(devices);

    // Заполняем список имён камер
    for (const auto& device : devices) {
        // Преобразуем Pylon::String_t в std::string
        std::string cameraName(device.GetFriendlyName().c_str());
        cameraList.push_back(cameraName);  // Добавляем имя камеры в список
    }

    return cameraList;
}

bool CameraGUI::connectToCamera(const std::string& cameraName) {
    if (connected) {
        camera.Close();  // Закрытие текущего подключения перед новым
    }

    DeviceInfoList_t devices;
    CTlFactory& factory = CTlFactory::GetInstance();
    factory.EnumerateDevices(devices);

    for (const auto& device : devices) {
        if (std::string(device.GetFriendlyName().c_str()) == cameraName) {
            camera.Attach(factory.CreateDevice(device));
            camera.Open();  // Открытие камеры
            connected = true;
            return true;
        }
    }

    std::cerr << "Камера с именем " << cameraName << " не найдена." << std::endl;
    return false;  // Камера не найдена
}

void CameraGUI::disconnectCamera() {
    if (connected) {
        camera.Close();  // Закрытие камеры
        connected = false;
    }
}

bool CameraGUI::isConnected() const {
    return camera.IsOpen();
}


cv::Mat CameraGUI::captureImage() {
    if (!camera.IsGrabbing()) {
        camera.StartGrabbing();
    }

    CGrabResultPtr ptrGrabResult;
    camera.RetrieveResult(5000, ptrGrabResult, TimeoutHandling_ThrowException);

    if (ptrGrabResult->GrabSucceeded()) {
        return cv::Mat(ptrGrabResult->GetHeight(), ptrGrabResult->GetWidth(), CV_8UC1, ptrGrabResult->GetBuffer());
    } else {
        std::cerr << "Ошибка захвата изображения." << std::endl;
        return cv::Mat();  // Возвращаем пустое изображение в случае ошибки
    }
}