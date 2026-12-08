#pragma once

#include "RegexProcessor.h"

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui {
    class RegexRulesDialog;
}
QT_END_NAMESPACE

class RegexRulesDialog : public QDialog
{
    Q_OBJECT

    private:
        Ui::RegexRulesDialog* ui;
        RegexProcessor& processor;
        void refreshTable();

    public:
    RegexRulesDialog(RegexProcessor& processor, QWidget* parent = nullptr);
    ~RegexRulesDialog();

    private slots:
        void handleAddRule();
        void handleRemoveRule();
        void handleClearRules();
        void handleClose();

    signals:
        void rulesChanged();
};
