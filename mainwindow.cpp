#include "mainwindow.hpp"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QMouseEvent>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    QWidget *clickedWidget = childAt(event->pos());

    if (!clickedWidget || clickedWidget == centralWidget()) {
        ui->nameEdit->clearFocus();
        ui->descEdit->clearFocus();
        ui->factorSpinBox->clearFocus();
        ui->typeEdit->clearFocus();
    }

    QMainWindow::mousePressEvent(event);
}

void MainWindow::fillFormFromShield(const Shield& s)
{
    ui->nameEdit->setText(s.name);
    ui->descEdit->setText(s.description);
    ui->factorSpinBox->setText(QString::number(s.defenseFactor));
    ui->typeEdit->setText(s.defenseType);
}

Shield MainWindow::collectFormData() const
{
    return Shield(
        ui->nameEdit->text(),
        ui->descEdit->toPlainText(),
        ui->factorSpinBox->text().toDouble(),
        ui->typeEdit->text()
        );
}

void MainWindow::on_okButton_clicked()
{
    Shield s = collectFormData();
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить JSON", "", "JSON (*.json)");
    if (fileName.isEmpty()) return;
    s.saveToFile(fileName);
    QMessageBox::information(this, "Готово", "Объект сохранён в JSON.");
}

void MainWindow::on_loadTxtButton_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Открыть TXT", "", "Текстовые файлы (*.txt)");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    QString name, desc, type;
    double factor = 0.0;

    while (!file.atEnd()) {
        QString line = file.readLine().trimmed();
        if (line.startsWith("Название:"))
            name = line.mid(QString("Название:").length()).trimmed();
        else if (line.startsWith("Описание:"))
            desc = line.mid(QString("Описание:").length()).trimmed();
        else if (line.startsWith("Коэффициент защиты:"))
            factor = line.mid(QString("Коэффициент защиты:").length()).trimmed().toDouble();
        else if (line.startsWith("Тип защиты:"))
            type = line.mid(QString("Тип защиты:").length()).trimmed();
    }

    file.close();

    Shield s(name, desc, factor, type);
    fillFormFromShield(s);
    QMessageBox::information(this, "Загружено", "Данные из TXT перенесены в форму. Нажмите OK, чтобы сохранить как JSON.");
}