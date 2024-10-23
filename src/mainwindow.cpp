#include "mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);  // Инициализация интерфейса

    // Привязка сигнала нажатия кнопки к нашему слоту ОБРАЗЕЦ
//   connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::on_pushButton_clicked);

}

MainWindow::~MainWindow() {
    delete ui;  // Удаление UI, чтобы избежать утечек памяти
}

// Реализация слота для кнопки
void MainWindow::on_pushButton_clicked() {
    QMessageBox::information(this, "Кнопка нажата", "Вы нажали кнопку!");
}
void MainWindow::on_pushButton_2_clicked() {
    QMessageBox::information(this, "Привет, мир!", "Привет, мир!");
}

void MainWindow::on_pushButton_3_clicked() {
    QMessageBox::information(this, "Пока, мир!", "Пока, мир!");
}

void MainWindow::on_pushButton_4_clicked() {
    QApplication::quit();
}
