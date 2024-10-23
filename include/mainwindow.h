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

private slots:
    void on_pushButton_clicked();  // добавь слот для нажатой кнопки
    void on_pushButton_2_clicked();  // добавь слот для второй кнопки
    void on_pushButton_3_clicked();  // добавь слот для третьей кнопки
    void on_pushButton_4_clicked();  // добавь слот для третьей кнопки
private:
    Ui::MainWindow *ui;  // Указатель на UI
};

#endif // MAINWINDOW_H
