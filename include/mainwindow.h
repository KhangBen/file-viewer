#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <FileMode.h>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void handleOpenFile();
    void handleOpenDirectory();
    void handleRegexRules();
    void handleCapture();

private:
    Ui::MainWindow *ui;
    FileMode* activeMode = nullptr;

};

#endif // MAINWINDOW_H