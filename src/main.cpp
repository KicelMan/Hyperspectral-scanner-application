// #include <QApplication>  // Подключение QApplication для запуска приложения
// #include "mainwindow.h"  // Подключение главного окна
// #include "configer.h"
// #include "logger.h"
// #include <QStyleFactory>



// int main(int argc, char *argv[]) {

// setlocale(LC_ALL, "Russian");
//     std::string resources_folder = "resources";
//     std::string log_folder = "log";
    
//     // Проверка наличия папки resources
//     if (!fs::exists(resources_folder)) {
//         fs::create_directories(resources_folder);
//     }
//     //   if (!fs::exists(log_folder)) {
//     //     fs::create_directories(log_folder);
//     // }

//     setupLogger();

//     std::string json_file_path = resources_folder + "/config.json"; 
//     json_init(json_file_path);

//     QApplication app(argc, argv);  // Создаём объект приложения
//       app.setStyle(QStyleFactory::create("Windows"));

//     // QStringList styles = QStyleFactory::keys();
//     // for (const QString& style : styles)
//     //     spdlog::info(style.toStdString());


//     MainWindow window;
//       // Создаём объект главного окна
//     window.resize(1600, 900); // Установка начального размера окна
//     window.show();  // Отображаем главное окно

//     return app.exec();  // Запускаем цикл обработки событий
// }


// main.cpp
#include <QApplication>
#include "MainWindow.h"
#include "Configer.h"
#include "Logger.h"

int main(int argc, char *argv[]) {
    setlocale(LC_ALL, "Russian");

    // Инициализация логгера
    setupLogger();

    // Инициализация конфигурации
    std::string resourcesFolder = "resources";
    std::string jsonFilePath = resourcesFolder + "/config.json";
    json_init(jsonFilePath);

    QApplication app(argc, argv);
    app.setStyle("Fusion");

    MainWindow window;
    window.resize(1600, 900);
    window.show();

    return app.exec();
}
