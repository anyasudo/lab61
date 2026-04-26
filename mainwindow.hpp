#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP

#include <QMainWindow>
#include "shield.hpp"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_okButton_clicked();
    void on_loadTxtButton_clicked();

private:
    Ui::MainWindow *ui;
    void fillFormFromShield(const Shield& s);
    Shield collectFormData() const;

protected:
    void mousePressEvent(QMouseEvent *event) override;
};

#endif // MAINWINDOW_HPP