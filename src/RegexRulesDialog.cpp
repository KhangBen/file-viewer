#include "RegexRulesDialog.h"
#include "ui_RegexRulesDialog.h"

#include <QDebug>
#include <QMessageBox>
#include <QString>

// RegexRulesDialog

RegexRulesDialog::RegexRulesDialog(RegexProcessor& processor, QWidget* parent)
    : QDialog(parent)
    , ui(new Ui::RegexRulesDialog)
    , processor(processor)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    this->setWindowTitle("Regex Rules");

    // connect(ui->objectName, SIGNAL(clicked()),this,SLOT(on_objectName_clicked()));
    connect(ui->addRuleButton, SIGNAL(clicked()),this,SLOT(handleAddRule()));
    connect(ui->removeRuleButton, SIGNAL(clicked()),this,SLOT(handleRemoveRule()));
    connect(ui->clearAllButton, SIGNAL(clicked()),this,SLOT(handleClearRules()));
    connect(ui->closeButton, SIGNAL(clicked()),this,SLOT(handleClose()));

    // calling refresh table
    refreshTable();
    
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
        emit rulesChanged();
    }

}

void RegexRulesDialog::handleRemoveRule()
{
    qDebug() << "Remove Rule Button Clicked";

    if (ui->rulesTable->selectionModel()->hasSelection())
    {
        // get the row selected from the user
        int row = ui->rulesTable->currentRow();

        // removing the row
        processor.removeRule(row);

        // refresh the table
        refreshTable();

        emit rulesChanged();
    }
}

void RegexRulesDialog::handleClearRules()
{
    qDebug() << "Clear Rule Button Clicked";
    
    // clear all the rules
    processor.clearRule();

    // refresh the table
    refreshTable();

    emit rulesChanged();
}

void RegexRulesDialog::handleClose()
{
    qDebug() << "Close Button Clicked";
    accept();
}

void RegexRulesDialog::refreshTable()
{
    qDebug() << "Refreshing Table Implementation...";

    // retrieve the vector
    const vector<RegexRule>& rules = processor.getRules();

    // setting row count
    ui->rulesTable->setRowCount(rules.size());

    // populating the table
    for (int row = 0; row < rules.size(); row++)
    {
        ui->rulesTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(rules[row].patternText)));

        QString operation; 

        if (rules[row].type == RuleType::HIGHLIGHT)
        {
            operation = "Highlight";
        }
        else
        {
            operation = "Filter";
        }

        ui->rulesTable->setItem(row, 1, new QTableWidgetItem(operation));
    }
}



