#pragma once

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui {
    class CaptureDialog;
}
QT_END_NAMESPACE

class CaptureDialog : public QDialog
{
    Q_OBJECT

    private:
        Ui::CaptureDialog* ui;

    public:
        CaptureDialog(const QString& text, QWidget* parent = nullptr);
        ~CaptureDialog();

    private slots:

        void handleClose();

    
};
