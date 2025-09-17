#ifndef PRODUCTDIALOG_H
#define PRODUCTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QDateEdit>
#include "product.h"

class ProductDialog : public QDialog {
    Q_OBJECT

public:
    ProductDialog(QWidget *parent = nullptr);
    ProductDialog(const Product &product, QWidget *parent = nullptr);
    
    Product getProduct() const;
    void setProduct(const Product &product);

private slots:
    void validateInput();

private:
    void setupUI();
    void connectSignals();
    
    QLineEdit *idEdit;
    QLineEdit *nameEdit;
    QLineEdit *specEdit;
    QDoubleSpinBox *priceSpinBox;
    QLineEdit *supplierEdit;
    QSpinBox *quantitySpinBox;
    QSpinBox *minStockSpinBox;
    
    QPushButton *okButton;
    QPushButton *cancelButton;
    
    Product currentProduct;
    bool isEditMode;
};

#endif // PRODUCTDIALOG_H