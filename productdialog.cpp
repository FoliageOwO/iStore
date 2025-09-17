#include "productdialog.h"
#include <QMessageBox>

ProductDialog::ProductDialog(QWidget *parent) : QDialog(parent), isEditMode(false) {
    setupUI();
    connectSignals();
    setWindowTitle("添加商品");
}

ProductDialog::ProductDialog(const Product &product, QWidget *parent) : QDialog(parent), isEditMode(true) {
    setupUI();
    connectSignals();
    setWindowTitle("编辑商品");
    setProduct(product);
}

void ProductDialog::setupUI() {
    idEdit = new QLineEdit;
    nameEdit = new QLineEdit;
    specEdit = new QLineEdit;
    
    priceSpinBox = new QDoubleSpinBox;
    priceSpinBox->setMinimum(0.0);
    priceSpinBox->setMaximum(999999.99);
    priceSpinBox->setDecimals(2);
    priceSpinBox->setPrefix("¥ ");
    
    supplierEdit = new QLineEdit;
    
    quantitySpinBox = new QSpinBox;
    quantitySpinBox->setMinimum(0);
    quantitySpinBox->setMaximum(999999);
    quantitySpinBox->setSuffix(" 件");
    
    minStockSpinBox = new QSpinBox;
    minStockSpinBox->setMinimum(0);
    minStockSpinBox->setMaximum(999999);
    minStockSpinBox->setSuffix(" 件");
    
    okButton = new QPushButton("确定");
    cancelButton = new QPushButton("取消");
    
    okButton->setDefault(true);
    okButton->setAutoDefault(true);
    
    QFormLayout *formLayout = new QFormLayout;
    formLayout->addRow("商品编号:", idEdit);
    formLayout->addRow("商品名称:", nameEdit);
    formLayout->addRow("规格:", specEdit);
    formLayout->addRow("单价:", priceSpinBox);
    formLayout->addRow("供应商:", supplierEdit);
    formLayout->addRow("库存数量:", quantitySpinBox);
    formLayout->addRow("最低库存:", minStockSpinBox);
    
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
    
    if (isEditMode) {
        idEdit->setReadOnly(true);
        idEdit->setStyleSheet("background-color: #f0f0f0;");
    }
    
    setModal(true);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
}

void ProductDialog::connectSignals() {
    connect(okButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(idEdit, &QLineEdit::textChanged, this, &ProductDialog::validateInput);
    connect(nameEdit, &QLineEdit::textChanged, this, &ProductDialog::validateInput);
}

void ProductDialog::validateInput() {
    bool valid = !idEdit->text().isEmpty() && !nameEdit->text().isEmpty();
    okButton->setEnabled(valid);
}

Product ProductDialog::getProduct() const {
    Product product;
    product.setId(idEdit->text());
    product.setName(nameEdit->text());
    product.setSpecification(specEdit->text());
    product.setPrice(priceSpinBox->value());
    product.setSupplier(supplierEdit->text());
    product.setQuantity(quantitySpinBox->value());
    product.setMinStock(minStockSpinBox->value());
    return product;
}

void ProductDialog::setProduct(const Product &product) {
    currentProduct = product;
    idEdit->setText(product.getId());
    nameEdit->setText(product.getName());
    specEdit->setText(product.getSpecification());
    priceSpinBox->setValue(product.getPrice());
    supplierEdit->setText(product.getSupplier());
    quantitySpinBox->setValue(product.getQuantity());
    minStockSpinBox->setValue(product.getMinStock());
}