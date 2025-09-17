#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QDate>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , inventoryManager(new InventoryManager)
{
    ui->setupUi(this);
    setupUI();
    setupConnections();
    
    TestData::initializeInventory(inventoryManager);
    
    loadProducts();
    loadTransactions();
    updateStatistics();
    updateLowStockWarning();
}

MainWindow::~MainWindow()
{
    delete ui;
    delete inventoryManager;
}

void MainWindow::setupUI() {
    ui->startDateEdit->setDate(QDate::currentDate().addMonths(-1));
    ui->endDateEdit->setDate(QDate::currentDate());
    
    ui->productTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->productTable->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->productTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->productTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->productTable->verticalHeader()->setVisible(false);
    
    ui->transactionTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->transactionTable->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->transactionTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->transactionTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->transactionTable->verticalHeader()->setVisible(false);
    
    setWindowTitle("商品库存管理系统");
    resize(1300, 900);
    
    ui->tabWidget->setTabIcon(0, QIcon());
    ui->tabWidget->setTabIcon(1, QIcon());
    ui->tabWidget->setTabIcon(2, QIcon());
}

void MainWindow::setupConnections() {
    connect(ui->productTable, &QTableWidget::itemDoubleClicked, this, &MainWindow::on_productTable_itemDoubleClicked);
    connect(ui->filterButton, &QPushButton::clicked, this, &MainWindow::on_filterButton_clicked);
}

void MainWindow::loadProducts() {
    ui->productTable->setRowCount(0);
    QVector<Product> products = inventoryManager->getAllProducts();
    
    for (const auto &product : products) {
        int row = ui->productTable->rowCount();
        ui->productTable->insertRow(row);
        
        ui->productTable->setItem(row, 0, new QTableWidgetItem(product.getId()));
        ui->productTable->setItem(row, 1, new QTableWidgetItem(product.getName()));
        ui->productTable->setItem(row, 2, new QTableWidgetItem(product.getSpecification()));
        ui->productTable->setItem(row, 3, new QTableWidgetItem(QString::number(product.getPrice(), 'f', 2)));
        ui->productTable->setItem(row, 4, new QTableWidgetItem(product.getSupplier()));
        ui->productTable->setItem(row, 5, new QTableWidgetItem(QString::number(product.getQuantity())));
        ui->productTable->setItem(row, 6, new QTableWidgetItem(QString::number(product.getMinStock())));
        ui->productTable->setItem(row, 7, new QTableWidgetItem(product.getLastUpdated().toString("yyyy-MM-dd")));
        
        if (product.isLowStock()) {
            for (int col = 0; col < ui->productTable->columnCount(); ++col) {
                ui->productTable->item(row, col)->setBackground(QColor(255, 200, 200));
            }
        }
    }
}

void MainWindow::loadTransactions() {
    ui->transactionTable->setRowCount(0);
    QVector<InventoryManager::Transaction> transactions = inventoryManager->getTransactions();
    
    for (const auto &transaction : transactions) {
        int row = ui->transactionTable->rowCount();
        ui->transactionTable->insertRow(row);
        
        ui->transactionTable->setItem(row, 0, new QTableWidgetItem(transaction.productId));
        
        QString typeText = (transaction.type == "IN") ? "入库" : "出库";
        ui->transactionTable->setItem(row, 1, new QTableWidgetItem(typeText));
        ui->transactionTable->setItem(row, 2, new QTableWidgetItem(QString::number(transaction.quantity)));
        ui->transactionTable->setItem(row, 3, new QTableWidgetItem(transaction.date.toString("yyyy-MM-dd")));
        
        QString handlerOrDept = (transaction.type == "IN") ? transaction.handler : transaction.department;
        ui->transactionTable->setItem(row, 4, new QTableWidgetItem(handlerOrDept));
    }
}

void MainWindow::updateStatistics() {
    QVector<Product> products = inventoryManager->getAllProducts();
    
    int totalProducts = products.size();
    int totalQuantity = 0;
    double totalValue = 0.0;
    
    for (const auto &product : products) {
        totalQuantity += product.getQuantity();
        totalValue += product.getPrice() * product.getQuantity();
    }
    
    QString formattedTotalProducts = QString::number(totalProducts);
    formattedTotalProducts = addCommas(formattedTotalProducts);
    
    QString formattedTotalQuantity = QString::number(totalQuantity);
    formattedTotalQuantity = addCommas(formattedTotalQuantity);
    
    QString formattedTotalValue = "¥" + QString::number(totalValue, 'f', 2);
    QStringList parts = formattedTotalValue.split(".");
    if (parts.size() == 2) {
        QString integerPart = parts[0].mid(1);
        integerPart = addCommas(integerPart);
        formattedTotalValue = "¥" + integerPart + "." + parts[1];
    }
    
    ui->totalProductsLabel->setText(formattedTotalProducts);
    ui->totalQuantityLabel->setText(formattedTotalQuantity);
    ui->totalValueLabel->setText(formattedTotalValue);
}

void MainWindow::updateLowStockWarning() {
    QVector<Product> lowStockProducts = inventoryManager->getLowStockProducts();
    int count = lowStockProducts.size();
    
    ui->lowStockLabel->setText(QString("低库存商品: %1").arg(count));
    
    if (count > 0) {
        ui->lowStockLabel->setStyleSheet("color: red; font-weight: bold;");
        showLowStockWarning();
    } else {
        ui->lowStockLabel->setStyleSheet("color: green; font-weight: bold;");
    }
}

void MainWindow::showLowStockWarning() {
    QVector<Product> lowStockProducts = inventoryManager->getLowStockProducts();
    if (lowStockProducts.isEmpty()) return;
    
    QString message = "以下商品库存不足:\n";
    for (const auto &product : lowStockProducts) {
        message += QString("- %1 (%2): %3件\n").arg(product.getName(), product.getId()).arg(product.getQuantity());
    }
    message += "\n请及时补货!";
    
    ui->statusbar->showMessage("警告: 有商品库存不足", 5000);
}

QString MainWindow::addCommas(const QString &str) {
    QString result = str;
    QRegularExpression regExp("(\\d)(?=(\\d{3})+(?!\\d))");
    
    QRegularExpressionMatchIterator it = regExp.globalMatch(result);
    int offset = 0;
    while (it.hasNext()) {
        QRegularExpressionMatch match = it.next();
        int pos = match.capturedStart() + offset;
        result.insert(pos + 1, ",");
        offset += 1;
    }
    
    return result;
}

void MainWindow::on_addProductButton_clicked() {
    ProductDialog dialog(this);
    int result = dialog.exec();
    
    if (result == QDialog::Accepted) {
        Product product = dialog.getProduct();
        if (inventoryManager->addProduct(product)) {
            loadProducts();
            updateStatistics();
            updateLowStockWarning();
            ui->statusbar->showMessage("商品添加成功", 2000);
        } else {
            QMessageBox::warning(this, "添加失败", "商品编号已存在");
        }
    }
}

void MainWindow::on_editProductButton_clicked() {
    if (ui->productTable->currentRow() < 0) {
        QMessageBox::information(this, "提示", "请先选择要编辑的商品");
        return;
    }
    
    QString productId = ui->productTable->item(ui->productTable->currentRow(), 0)->text();
    Product* product = inventoryManager->findProduct(productId);
    
    if (product) {
        ProductDialog dialog(*product, this);
        if (dialog.exec() == QDialog::Accepted) {
            Product updatedProduct = dialog.getProduct();
            if (inventoryManager->updateProduct(updatedProduct)) {
                loadProducts();
                updateStatistics();
                updateLowStockWarning();
                ui->statusbar->showMessage("商品信息已更新", 2000);
            } else {
                QMessageBox::warning(this, "更新失败", "更新商品信息时出错");
            }
        }
    }
}

void MainWindow::on_deleteProductButton_clicked() {
    if (ui->productTable->currentRow() < 0) {
        QMessageBox::information(this, "提示", "请先选择要删除的商品");
        return;
    }
    
    QString productId = ui->productTable->item(ui->productTable->currentRow(), 0)->text();
    Product* product = inventoryManager->findProduct(productId);
    
    if (product) {
        int ret = QMessageBox::question(this, "确认删除", 
                                       QString("确定要删除商品 [%1] %2 吗?").arg(productId, product->getName()),
                                       QMessageBox::Yes | QMessageBox::No);
        if (ret == QMessageBox::Yes) {
            if (inventoryManager->removeProduct(productId)) {
                loadProducts();
                updateStatistics();
                updateLowStockWarning();
                ui->statusbar->showMessage("商品已删除", 2000);
            } else {
                QMessageBox::warning(this, "删除失败", "删除商品时出错");
            }
        }
    }
}

void MainWindow::on_searchButton_clicked() {
    QString keyword = ui->searchEdit->text().trimmed();
    if (keyword.isEmpty()) {
        loadProducts();
        return;
    }
    
    ui->productTable->setRowCount(0);
    QVector<Product> products = inventoryManager->searchProducts(keyword);
    
    for (const auto &product : products) {
        int row = ui->productTable->rowCount();
        ui->productTable->insertRow(row);
        
        ui->productTable->setItem(row, 0, new QTableWidgetItem(product.getId()));
        ui->productTable->setItem(row, 1, new QTableWidgetItem(product.getName()));
        ui->productTable->setItem(row, 2, new QTableWidgetItem(product.getSpecification()));
        ui->productTable->setItem(row, 3, new QTableWidgetItem(QString::number(product.getPrice(), 'f', 2)));
        ui->productTable->setItem(row, 4, new QTableWidgetItem(product.getSupplier()));
        ui->productTable->setItem(row, 5, new QTableWidgetItem(QString::number(product.getQuantity())));
        ui->productTable->setItem(row, 6, new QTableWidgetItem(QString::number(product.getMinStock())));
        ui->productTable->setItem(row, 7, new QTableWidgetItem(product.getLastUpdated().toString("yyyy-MM-dd")));
        
        if (product.isLowStock()) {
            for (int col = 0; col < ui->productTable->columnCount(); ++col) {
                ui->productTable->item(row, col)->setBackground(QColor(255, 200, 200));
            }
        }
    }
}

void MainWindow::on_productTable_itemDoubleClicked(QTableWidgetItem *item) {
    Q_UNUSED(item);
    on_editProductButton_clicked();
}

void MainWindow::on_stockInButton_clicked() {
    StockDialog dialog(inventoryManager, true, this);
    int result = dialog.exec();
    
    if (result == QDialog::Accepted) {
        QString productId = dialog.getProductId();
        int quantity = dialog.getQuantity();
        QString handler = dialog.getHandler();
        QDate date = dialog.getDate();
        
        if (inventoryManager->stockIn(productId, quantity, handler, date)) {
            loadProducts();
            loadTransactions();
            updateStatistics();
            updateLowStockWarning();
            ui->statusbar->showMessage("商品入库成功", 2000);
        } else {
            QMessageBox::warning(this, "入库失败", "入库操作失败，请检查商品是否存在");
        }
    }
}

void MainWindow::on_stockOutButton_clicked() {
    StockDialog dialog(inventoryManager, false, this);
    int result = dialog.exec();
    
    if (result == QDialog::Accepted) {
        QString productId = dialog.getProductId();
        int quantity = dialog.getQuantity();
        QString department = dialog.getDepartment();
        QDate date = dialog.getDate();
        
        if (inventoryManager->stockOut(productId, quantity, department, date)) {
            loadProducts();
            loadTransactions();
            updateStatistics();
            updateLowStockWarning();
            ui->statusbar->showMessage("商品出库成功", 2000);
        } else {
            QMessageBox::warning(this, "出库失败", "出库操作失败，请检查商品是否存在或库存是否充足");
        }
    }
}

void MainWindow::on_filterButton_clicked() {
    QDate startDate = ui->startDateEdit->date();
    QDate endDate = ui->endDateEdit->date();
    
    if (startDate > endDate) {
        QMessageBox::warning(this, "日期错误", "开始日期不能晚于结束日期");
        return;
    }
    
    ui->transactionTable->setRowCount(0);
    QVector<InventoryManager::Transaction> transactions = inventoryManager->getTransactionsByDate(startDate, endDate);
    
    for (const auto &transaction : transactions) {
        int row = ui->transactionTable->rowCount();
        ui->transactionTable->insertRow(row);
        
        ui->transactionTable->setItem(row, 0, new QTableWidgetItem(transaction.productId));
        
        QString typeText = (transaction.type == "IN") ? "入库" : "出库";
        ui->transactionTable->setItem(row, 1, new QTableWidgetItem(typeText));
        ui->transactionTable->setItem(row, 2, new QTableWidgetItem(QString::number(transaction.quantity)));
        ui->transactionTable->setItem(row, 3, new QTableWidgetItem(transaction.date.toString("yyyy-MM-dd")));
        
        QString handlerOrDept = (transaction.type == "IN") ? transaction.handler : transaction.department;
        ui->transactionTable->setItem(row, 4, new QTableWidgetItem(handlerOrDept));
    }
}

void MainWindow::on_generateReportButton_clicked() {
    ReportDialog dialog(inventoryManager, this);
    dialog.exec();
}