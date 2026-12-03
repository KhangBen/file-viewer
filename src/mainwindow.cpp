#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "SingleFileFactory.h"

#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("FileViewer");

    // connect(ui->objectName, SIGNAL(clicked()),this,SLOT(on_objectName_clicked()));
    connect(ui->openFile, SIGNAL(clicked()),this,SLOT(handleOpenFile()));
    connect(ui->openDirectory, SIGNAL(clicked()),this,SLOT(handleOpenDirectory()));
    connect(ui->regexRules, SIGNAL(clicked()),this,SLOT(handleRegexRules()));
    connect(ui->capture, SIGNAL(clicked()),this,SLOT(handleCapture()));

    ui->filePath->setText("Current File: ");
}

MainWindow::~MainWindow()
{
    qDebug() << "Quitting Program";
    delete ui;
    delete activeMode;
}

void MainWindow::handleOpenFile()
{
    qDebug() << "Open File button clicked";
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("Open File"),
        ".",
        tr("Log Files (*.txt *.log)")
    );

    // user canceled the file opener
    if (fileName.isEmpty())
    {
        qDebug() << "No File";
        return;
    }

    // get the current directory 
    QDir current_dir(".");

    // get the relative directory of the filename using current directory
    QString relative_dir = current_dir.relativeFilePath(fileName);

    // showing the textbox as the relative directory
    ui->filePath->setText("   Current File: " + relative_dir);
    qDebug() << "Opening File: " + relative_dir;

    // creating SingleFileFactory object
    SingleFileFactory singleFactory;

    // call createMode() with the selected path and store returned object in activeMode
    delete activeMode;
    activeMode = singleFactory.createMode(fileName.toStdString());

    // call checkForUpdates()
    string text_output = activeMode->checkForUpdates();

    // display returned text in GUI
    ui->fileOutput->setText(QString::fromStdString(text_output));

}

void MainWindow::handleOpenDirectory()
{
    qDebug() << "Open Directory button clicked";
}

void MainWindow::handleRegexRules()
{
    qDebug() << "Regex Rules button clicked";
}

void MainWindow::handleCapture()
{
    qDebug() << "Capture button clicked";
}