#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>   // Подключение базового класса QMainWindow
#include "ui_mainwindow.h"  // Подключение сгенерированного UI-файла

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);  // Конструктор
    ~MainWindow();  // Деструктор


private:
    Ui::MainWindow *ui;  // Указатель на UI
};

#endif // MAINWINDOW_H
