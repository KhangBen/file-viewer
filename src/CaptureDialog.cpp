#include "CaptureDialog.h"
#include "ui_CaptureDialog.h"

#include <QDebug>


CaptureDialog::CaptureDialog(const QString& text, QWidget* parent)
    : QDialog(parent)
    , ui(new Ui::CaptureDialog)
{
    ui->setupUi(this);

    ui->capturedText->setPlainText(text);

    setAttribute(Qt::WA_DeleteOnClose);
    
    connect(ui->closeButton, SIGNAL(clicked()), this, SLOT(handleClose()));

}

CaptureDialog::~CaptureDialog()
{
    qDebug() << "Quitting Capture Dialog";
    delete ui;
}


void CaptureDialog::handleClose()
{
    qDebug() << "Close Button Clicked";
    accept();
}
