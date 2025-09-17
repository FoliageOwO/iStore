#include "stockdialog.h"
#include <QMessageBox>

StockDialog::StockDialog(InventoryManager *inventory, bool isInStock, QWidget *parent) 
    : QDialog(parent), inventoryManager(inventory), isInStockMode(isInStock) {
    setupUI(isInStock);
    connectSignals();
    populateProductList();
    
    if (isInStock) {
        setWindowTitle("商品入库");
    } else {
        setWindowTitle("商品出库");
    }
}

void StockDialog::setupUI(bool isInStock) {
    productCombo = new QComboBox;
    productCombo->setMinimumHeight(35);
    
    quantitySpinBox = new QSpinBox;
    quantitySpinBox->setMinimum(1);
    quantitySpinBox->setMaximum(999999);
    quantitySpinBox->setSuffix(" 件");
    quantitySpinBox->setMinimumHeight(35);
    
    handlerEdit = new QLineEdit;
    departmentEdit = new QLineEdit;
    
    dateEdit = new QDateEdit;
    dateEdit->setDate(QDate::currentDate());
    dateEdit->setDisplayFormat("yyyy-MM-dd");
    dateEdit->setMinimumHeight(35);
    dateEdit->setCalendarPopup(true);
    
    okButton = new QPushButton("确定");
    cancelButton = new QPushButton("取消");
    okButton->setEnabled(false);
    
    okButton->setDefault(true);
    okButton->setAutoDefault(true);
    
    QFormLayout *formLayout = new QFormLayout;
    formLayout->addRow("商品:", productCombo);
    formLayout->addRow("数量:", quantitySpinBox);
    
    if (isInStock) {
        formLayout->addRow("经手人:", handlerEdit);
    } else {
        formLayout->addRow("领用部门:", departmentEdit);
    }
    
    formLayout->addRow("日期:", dateEdit);
    
    formLayout->setRowWrapPolicy(QFormLayout::DontWrapRows);
    formLayout->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    formLayout->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    
    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addLayout(formLayout);
    mainLayout->addLayout(buttonLayout);
    
    mainLayout->setSpacing(15);
    formLayout->setVerticalSpacing(12);
    
    setLayout(mainLayout);
    
    setModal(true);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
}

void StockDialog::connectSignals() {
    connect(okButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(productCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &StockDialog::onProductSelected);
    connect(quantitySpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &StockDialog::validateInput);
    
    if (isInStockMode) {
        connect(handlerEdit, &QLineEdit::textChanged, this, &StockDialog::validateInput);
    } else {
        connect(departmentEdit, &QLineEdit::textChanged, this, &StockDialog::validateInput);
    }
}

void StockDialog::populateProductList() {
    productCombo->clear();
    QVector<Product> products = inventoryManager->getAllProducts();
    for (const auto &product : products) {
        productCombo->addItem(product.getName() + " (" + product.getId() + ")", product.getId());
    }
}

void StockDialog::onProductSelected(int index) {
    Q_UNUSED(index);
    validateInput();
}

void StockDialog::validateInput() {
    bool valid = productCombo->currentIndex() >= 0 && quantitySpinBox->value() > 0;
    
    if (isInStockMode) {
        valid = valid && !handlerEdit->text().trimmed().isEmpty();
    } else {
        valid = valid && !departmentEdit->text().trimmed().isEmpty();
    }
    
    okButton->setEnabled(valid);
}

QString StockDialog::getProductId() const {
    return productCombo->currentData().toString();
}

int StockDialog::getQuantity() const {
    return quantitySpinBox->value();
}

QString StockDialog::getHandler() const {
    return handlerEdit->text();
}

QString StockDialog::getDepartment() const {
    return departmentEdit->text();
}

QDate StockDialog::getDate() const {
    return dateEdit->date();
}