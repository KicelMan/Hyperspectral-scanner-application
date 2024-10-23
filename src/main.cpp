#include <QApplication>  // Подключение QApplication для запуска приложения
#include "mainwindow.h"  // Подключение главного окна

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);  // Создаём объект приложения

    MainWindow window;  // Создаём объект главного окна
    window.show();  // Отображаем главное окно

    return app.exec();  // Запускаем цикл обработки событий
}
