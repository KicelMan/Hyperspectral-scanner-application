// #include <memory>
// #include <QApplication>

// #include "hyperspectral/devices/PlayerOneCameraDevice.hpp"
// #include "hyperspectral/devices/DummyLedController.hpp"
// #include "hyperspectral/pipeline/AcquisitionPipeline.hpp"
// #include "hyperspectral/ui/MainWindow.hpp"

// int main(int argc, char* argv[])
// {
//     QApplication app(argc, argv);

//     //
//     // --- ИНИЦИАЛИЗАЦИЯ УСТРОЙСТВ ---
//     //

//     // Реальная камера Player One
//     auto camera = std::make_shared<hyperspectral::devices::PlayerOneCameraDevice>(0);

//     // Dummy LED-контроллер пока оставляем — он работает независимо
//     auto ledController = std::make_shared<hyperspectral::devices::DummyLedController>();

//     //
//     // --- PIPELINE ---
//     //
//     auto pipeline = std::make_shared<hyperspectral::pipeline::AcquisitionPipeline>(
//         camera,
//         ledController
//     );

//     //
//     // --- UI ---
//     //
//     hyperspectral::ui::MainWindow window(nullptr, pipeline);
//     window.resize(800, 600);
//     window.show();

//     return app.exec();
// }


#include <memory>

#include <QApplication>

#include "hyperspectral/devices/DummyCamera.hpp"
#include "hyperspectral/devices/DummyLedController.hpp"
#include "hyperspectral/pipeline/AcquisitionPipeline.hpp"
#include "hyperspectral/ui/MainWindow.hpp"

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);

    auto camera = std::make_shared<hyperspectral::devices::DummyCamera>();
    auto ledController = std::make_shared<hyperspectral::devices::DummyLedController>();

    auto pipeline = std::make_shared<hyperspectral::pipeline::AcquisitionPipeline>(
        camera,
        ledController);

    hyperspectral::ui::MainWindow mainWindow(nullptr, pipeline);
    mainWindow.resize(800, 600);
    mainWindow.show();

    return application.exec();
}
