#ifndef STOCKDIALOG_H
#define STOCKDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QDateEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QComboBox>
#include "inventorymanager.h"

class StockDialog : public QDialog {
    Q_OBJECT

public:
    StockDialog(InventoryManager *inventory, bool isInStock, QWidget *parent = nullptr);
    
    QString getProductId() const;
    int getQuantity() const;
    QString getHandler() const; // For stock in
    QString getDepartment() const; // For stock out
    QDate getDate() const;

private slots:
    void validateInput();
    void onProductSelected(int index);

private:
    void setupUI(bool isInStock);
    void connectSignals();
    void populateProductList();
    
    InventoryManager *inventoryManager;
    bool isInStockMode;
    
    QComboBox *productCombo;
    QSpinBox *quantitySpinBox;
    QLineEdit *handlerEdit; // For stock in
    QLineEdit *departmentEdit; // For stock out
    QDateEdit *dateEdit;
    
    QPushButton *okButton;
    QPushButton *cancelButton;
};

#endif // STOCKDIALOG_H