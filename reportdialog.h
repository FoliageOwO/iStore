#ifndef REPORTDIALOG_H
#define REPORTDIALOG_H

#include <QDialog>
#include <QTableWidget>
#include <QDateEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QHeaderView>
#include "inventorymanager.h"

class ReportDialog : public QDialog {
    Q_OBJECT

public:
    ReportDialog(InventoryManager *inventory, QWidget *parent = nullptr);

private slots:
    void generateReport();
    void exportToCSV();

private:
    void setupUI();
    void connectSignals();
    
    InventoryManager *inventoryManager;
    
    QDateEdit *startDateEdit;
    QDateEdit *endDateEdit;
    QTableWidget *reportTable;
    
    QPushButton *generateButton;
    QPushButton *exportButton;
    QPushButton *closeButton;
};

#endif // REPORTDIALOG_H