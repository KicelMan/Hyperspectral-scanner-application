#ifndef CAMERAGUI_H
#define CAMERAGUI_H

#include <pylon/PylonIncludes.h>
#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include <GenApi/GenApi.h>


using namespace Pylon;
using namespace cv;
using namespace std;


class CameraGUI {
public:
    CameraGUI();  // Конструктор
    ~CameraGUI(); // Деструктор



    vector<string> detectCameras();  // Обнаружение камер
    bool connectToCamera(const string& cameraName);  // Подключение к камере
    void disconnectCamera();  // Отключение камеры
    bool isConnected() const;  // Проверка подключения
void setMono12Format();


cv::Mat captureImage();  // Метод для захвата изображения


private:
    CInstantCamera camera;
    bool connected;
};

#endif // CAMERAGUI_H
