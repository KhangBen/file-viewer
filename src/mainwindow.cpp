#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "SingleFileFactory.h"
#include "DirectoryFactory.h"
#include "RegexRulesDialog.h"
#include "CaptureDialog.h"

#include <QFileDialog>
#include <QScrollBar>
#include <QTextCharFormat>
#include <sstream>
#include <QTextDocumentFragment>
#include <QMessageBox>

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

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(handleFileUpdates()));
    timer->start(500);
}

MainWindow::~MainWindow()
{
    qDebug() << "Quitting Program";
    delete ui;
    delete activeMode;
}

void MainWindow::update(FileEvent event, const string& data)
{
    switch (event) 
    {
        case FileEvent::FILE_CHANGED:
        {
            // clear previous file's output
            ui->fileOutput->clear();

            // clear rawLogs
            rawLogs.clear();

            // showing the textbox as the relative directory
            // get the current directory 
            QDir current_dir(".");

            // get the relative directory of the filename using current directory
            QString relative_dir = current_dir.relativeFilePath(QString::fromStdString(data));

            // showing the textbox as the relative directory
            ui->filePath->setText("   Current File: " + relative_dir);
            qDebug() << "Opening File: " + relative_dir;          

            break;
        }

        case FileEvent::NEW_CONTENT:
        {
            // save the current scrollbar position
            QScrollBar* scrollBar = ui->fileOutput->verticalScrollBar();
            int previousPosition = scrollBar->value();

            // breaking down the data and applying regex if needed
            istringstream iss(data);
            string logRecord; 
            while (getline(iss, logRecord, '\n'))
            {
                rawLogs.push_back(logRecord);
                displayLine(logRecord);
            }

            // handle automatic scrolling
            if (ui->scrollCheckBox->isChecked())
                scrollBar->setValue(scrollBar->maximum());
            else   
                scrollBar->setValue(previousPosition);
            break;
        }
    }

}

void MainWindow::handleFileUpdates()
{
    if (activeMode == nullptr) {
        return;
    }

    activeMode->checkForUpdates();
}

void MainWindow::handleOpenFile()
{
    qDebug() << "Open File button clicked";

    // open file selection dialog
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

    // creating SingleFileFactory object
    SingleFileFactory singleFactory;

    // delete previous object
    delete activeMode;

    // remove previous file's output
    ui->fileOutput->clear();

    // clear rawLogs
    rawLogs.clear();

    // call createMode() with the selected path and store returned object in activeMode
    activeMode = singleFactory.createMode(fileName.toStdString());

    // Register MainWindow with the new Subject
    activeMode->attach(this);

    // read and displays the newly selected file's contents
    handleFileUpdates();

}

void MainWindow::handleOpenDirectory()
{
    qDebug() << "Open Directory button clicked";

    // open the directory dialog to get directory path
    QString directoryPath = QFileDialog::getExistingDirectory(
        this,
        tr("Open Directory"),
        ".",
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
    );

    // user canceled directory selection dialog
    if (directoryPath.isEmpty())
    {
        qDebug() << "user canceled directory selection dialog";
        return;
    }

    // create directory factory object
    DirectoryFactory directoryFactory;

    // delete previous object
    delete activeMode;

    // remove previous file's output
    ui->fileOutput->clear();

    // clear rawLogs
    rawLogs.clear();

    // waiting for log files in the directory
    ui->fileOutput->setText("Waiting for log files...");
    
    // call createMode() with the selected path and store returned object in activeMode
    activeMode = directoryFactory.createMode(directoryPath.toStdString());

    // Register MainWindow with the new Subject
    activeMode->attach(this);

    // read and displays the newly selected file's contents
    handleFileUpdates();
}

void MainWindow::handleRegexRules()
{
    qDebug() << "Regex Rules button clicked";

    RegexRulesDialog* regex = new RegexRulesDialog(processor, this);

    connect(regex, SIGNAL(rulesChanged()), this, SLOT(refreshDisplay()));

    regex->show();
}

void MainWindow::displayLine(const string& line)
{
    ProcessResult result = processor.process(line);

    // hide the information if the result is hidden
    if (result.hidden)
    {
        return;
    }

    // creating formatting object
    QTextCharFormat format;

    // if result is highlighted
    if (result.highlighted)
    {
        // configuring colors
        format.setBackground(Qt::yellow);
        format.setForeground(Qt::black);
    }


    // insert new content at the end of the document
    QTextCursor cursor = ui->fileOutput->textCursor();
    cursor.movePosition(QTextCursor::End);
    cursor.insertText(QString::fromStdString(line + "\n"), format);
}

void MainWindow::refreshDisplay()
{
    // save the current scrollbar position
    QScrollBar* scrollBar = ui->fileOutput->verticalScrollBar();
    int previousPosition = scrollBar->value();

    // clear the GUI textbox
    ui->fileOutput->clear();

    // iterate through the rawLogs
    for (const string& text : rawLogs)
    {
        // call displayLine() for each line
        displayLine(text);
    }

    // handle automatic scrolling
    if (ui->scrollCheckBox->isChecked())
        scrollBar->setValue(scrollBar->maximum());
    else   
        scrollBar->setValue(previousPosition);
}

void MainWindow::handleCapture()
{
    qDebug() << "Capture button clicked";

    // get the position of the cursor
    QTextCursor cursor = ui->fileOutput->textCursor();
    
    if (!cursor.hasSelection())
    {
        QMessageBox::warning(this,
            "No Text Selected",
            "Please highlight to select text.");
    }
    else
    {
        QString selectedText = cursor.selection().toPlainText();
        CaptureDialog* capture= new CaptureDialog(selectedText, this);
        capture->show();
    }



}