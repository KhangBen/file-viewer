#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "FileMode.h"
#include "Observer.h"
#include "RegexProcessor.h"

#include <vector>
#include <string>
#include <QTimer>
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow, public Observer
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

    void handleFileUpdates();
    void refreshDisplay();

private:
    Ui::MainWindow *ui;
    FileMode* activeMode = nullptr;
    QTimer *timer;

    void update(FileEvent event, const string& data) override;

    RegexProcessor processor; 
    vector<string> rawLogs;

    void displayLine(const string& line);
};

#endif // MAINWINDOW_H