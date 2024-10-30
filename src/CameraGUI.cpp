#include "CameraGUI.h"
#include <spdlog/spdlog.h>

CameraGUI::CameraGUI() : connected(false) {
    PylonInitialize();
    spdlog::info("Camera initialized.");
}

CameraGUI::~CameraGUI() {
    if (connected) {
        camera.Close();
    }
    PylonTerminate();
}

bool CameraGUI::isConnected() const {
    return camera.IsOpen();
}

std::vector<std::string> CameraGUI::detectCameras() {
    std::vector<std::string> cameraList;
    DeviceInfoList_t devices;
    CTlFactory& factory = CTlFactory::GetInstance();
    factory.EnumerateDevices(devices);

    for (const auto& device : devices) {
        cameraList.push_back(device.GetFriendlyName().c_str());
    }
    return cameraList;
}

bool CameraGUI::connectToCamera(const std::string& cameraName) {
    DeviceInfoList_t devices;
    CTlFactory& factory = CTlFactory::GetInstance();
    factory.EnumerateDevices(devices);

    for (const auto& device : devices) {
        if (std::string(device.GetFriendlyName().c_str()) == cameraName) {
            camera.Attach(factory.CreateDevice(device));
            camera.Open();
            connected = true;
            setMono8Format();
            spdlog::info("Connected to camera: {}", cameraName);
            return true;
        }
    }
    spdlog::warn("Failed to connect to camera: {}", cameraName);
    return false;
}

void CameraGUI::setMono8Format() {
    GenApi::INodeMap& nodeMap = camera.GetNodeMap();
    GenApi::CEnumerationPtr pixelFormat(nodeMap.GetNode("PixelFormat"));
    if (GenApi::IsAvailable(pixelFormat)) {
        pixelFormat->FromString("Mono8");
        spdlog::info("Set pixel format to Mono8.");
    } else {
        spdlog::warn("Failed to set pixel format to Mono8.");
    }
}

void CameraGUI::disconnectCamera() {
    if (connected) {
        camera.Close();
        connected = false;
        spdlog::info("Camera disconnected.");
    }
}

// cv::Mat CameraGUI::captureImage() {
//   // Проверяем,是否 камера уже запущена
//   if (!camera.IsGrabbing()) {
//     // Если нет, запускаем камеру
//     camera.StartGrabbing();
//   }

//   // Создаем указатель на результат захвата
//   CGrabResultPtr ptrGrabResult;

//   // Выполняем захват изображения с таймаутом 5 секунд
//   camera.RetrieveResult(100, ptrGrabResult, TimeoutHandling_ThrowException);

//   // Проверяем, успешно ли захватили изображение
//   if (ptrGrabResult->GrabSucceeded()) {
//     // Если да, создаем cv::Mat с корректными параметрами для изображения
//     cv::Mat image(ptrGrabResult->GetHeight(),
//                   ptrGrabResult->GetWidth(),
//                   CV_8UC1, // Mono8 формат
//                   ptrGrabResult->GetBuffer());

//     // Копируем данные для корректной обработки (если требуется)
//     return image.clone();
//   } else {
//     // Если нет, выводим ошибку и возвращаем пустой кадр
//     spdlog::error("Ошибка захвата, что то не так");
//     return cv::Mat();
//   }
// }


cv::Mat CameraGUI::captureImage() {
    // Проверяем, захватывает ли камера кадры
    if (!camera.IsGrabbing()) {
        camera.StartGrabbing(1);  // Захватываем только один кадр
    }

    // Указатель на результат захвата
    CGrabResultPtr ptrGrabResult;

    // Выполняем захват изображения с таймаутом 5 секунд
    camera.RetrieveResult(5000, ptrGrabResult, TimeoutHandling_ThrowException);

    // Проверяем успешность захвата
    if (ptrGrabResult->GrabSucceeded()) {
        spdlog::info("Захват изображения успешно выполнен. Размер: {}x{}",
                     ptrGrabResult->GetWidth(), ptrGrabResult->GetHeight());

        // Создаем cv::Mat с корректными параметрами для изображения
        cv::Mat image(ptrGrabResult->GetHeight(),
                      ptrGrabResult->GetWidth(),
                      CV_8UC1,  // Формат Mono8
                      ptrGrabResult->GetBuffer());

        // Останавливаем захват после получения одного кадра
        camera.StopGrabbing();

        return image.clone();  // Возвращаем копию изображения
    } else {
 std::string errorMessage = ptrGrabResult->GetErrorDescription().c_str();
        spdlog::error("Ошибка захвата: {}", errorMessage);
                return cv::Mat();  // Возвращаем пустое изображение при ошибке
    }
}
