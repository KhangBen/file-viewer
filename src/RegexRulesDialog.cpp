#include "RegexRulesDialog.h"
#include "ui_RegexRulesDialog.h"

#include "QDebug"
#include "QMessageBox"
// RegexRulesDialog

RegexRulesDialog::RegexRulesDialog(RegexProcessor& processor, QWidget* parent)
    : QDialog(parent)
    , ui(new Ui::RegexRulesDialog)
    , processor(processor)
{
    ui->setupUi(this);
    this->setWindowTitle("Regex Rules");

    // connect(ui->objectName, SIGNAL(clicked()),this,SLOT(on_objectName_clicked()));
    connect(ui->addRuleButton, SIGNAL(clicked()),this,SLOT(handleAddRule()));
    connect(ui->removeRuleButton, SIGNAL(clicked()),this,SLOT(handleRemoveRule()));
    connect(ui->clearAllButton, SIGNAL(clicked()),this,SLOT(handleClearRules()));
    connect(ui->closeButton, SIGNAL(clicked()),this,SLOT(handleClose()));
    
}

RegexRulesDialog::~RegexRulesDialog()
{
    qDebug() << "Quitting Regex Rule Dialog";
    delete ui;
}

void RegexRulesDialog::handleAddRule()
{
    qDebug() << "Add Rule Button Clicked";
    string userPatternInput = ui->patternInput->text().toStdString(); 

    int operationIndex = ui->ruleType->currentIndex();

    RuleType type = (operationIndex == 0) 
        ? RuleType::HIGHLIGHT 
        : RuleType::FILTER;

    if (userPatternInput.empty() || !processor.addRule(userPatternInput, type))
    {
        QMessageBox::warning(this,
            "Invalid Regular Expression",
            "Please enter a valid regular expression.");
    }
    else
    {
        ui->patternInput->clear();
        refreshTable();
    }

}

void RegexRulesDialog::handleRemoveRule()
{
    qDebug() << "Remove Rule Button Clicked";
}

void RegexRulesDialog::handleClearRules()
{
    qDebug() << "Clear Rule Button Clicked";
}

void RegexRulesDialog::handleClose()
{
    qDebug() << "Close Button Clicked";
    accept();
}

void RegexRulesDialog::refreshTable()
{
    qDebug() << "Refreshing Table Implementation...";
}



