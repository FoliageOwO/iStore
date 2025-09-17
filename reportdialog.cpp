#include "reportdialog.h"
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>
#include <QHeaderView>

ReportDialog::ReportDialog(InventoryManager *inventory, QWidget *parent) 
    : QDialog(parent), inventoryManager(inventory) {
    setupUI();
    connectSignals();
    setWindowTitle("库存报表");
    resize(800, 600);
}

void ReportDialog::setupUI() {
    startDateEdit = new QDateEdit;
    startDateEdit->setDate(QDate::currentDate().addDays(-30));
    startDateEdit->setDisplayFormat("yyyy-MM-dd");
    startDateEdit->setMinimumHeight(35);
    startDateEdit->setCalendarPopup(true);
    
    endDateEdit = new QDateEdit;
    endDateEdit->setDate(QDate::currentDate());
    endDateEdit->setDisplayFormat("yyyy-MM-dd");
    endDateEdit->setMinimumHeight(35);
    endDateEdit->setCalendarPopup(true);
    
    reportTable = new QTableWidget;
    reportTable->setColumnCount(6);
    reportTable->setHorizontalHeaderLabels(QStringList() << "商品编号" << "商品名称" << "入库数量" << "出库数量" << "库存余额" << "库存价值");
    reportTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    reportTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    reportTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    reportTable->verticalHeader()->setVisible(false);
    
    generateButton = new QPushButton("生成报表");
    exportButton = new QPushButton("导出CSV");
    closeButton = new QPushButton("关闭");
    
    generateButton->setDefault(true);
    generateButton->setAutoDefault(true);
    
    QFormLayout *dateLayout = new QFormLayout;
    dateLayout->addRow("开始日期:", startDateEdit);
    dateLayout->addRow("结束日期:", endDateEdit);
    
    dateLayout->setRowWrapPolicy(QFormLayout::DontWrapRows);
    dateLayout->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    dateLayout->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(generateButton);
    buttonLayout->addWidget(exportButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(closeButton);
    
    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addLayout(dateLayout);
    mainLayout->addWidget(reportTable);
    mainLayout->addLayout(buttonLayout);
    
    mainLayout->setSpacing(15);
    dateLayout->setVerticalSpacing(12);
    
    setLayout(mainLayout);
    
    setModal(true);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
}

void ReportDialog::connectSignals() {
    connect(generateButton, &QPushButton::clicked, this, &ReportDialog::generateReport);
    connect(exportButton, &QPushButton::clicked, this, &ReportDialog::exportToCSV);
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);
}

void ReportDialog::generateReport() {
    QDate startDate = startDateEdit->date();
    QDate endDate = endDateEdit->date();
    
    if (startDate > endDate) {
        QMessageBox::warning(this, "日期错误", "开始日期不能晚于结束日期");
        return;
    }
    
    QVector<InventoryManager::Transaction> transactions = inventoryManager->getTransactionsByDate(startDate, endDate);
    
    QMap<QString, Product*> productMap;
    QMap<QString, int> inQuantities;
    QMap<QString, int> outQuantities;
    
    QVector<Product> allProducts = inventoryManager->getAllProducts();
    for (const auto &product : allProducts) {
        productMap[product.getId()] = const_cast<Product*>(&product);
        inQuantities[product.getId()] = 0;
        outQuantities[product.getId()] = 0;
    }
    
    for (const auto &transaction : transactions) {
        if (transaction.type == "IN") {
            inQuantities[transaction.productId] += transaction.quantity;
        } else if (transaction.type == "OUT") {
            outQuantities[transaction.productId] += transaction.quantity;
        }
    }
    
    reportTable->setRowCount(productMap.size());
    int row = 0;
    
    for (auto it = productMap.constBegin(); it != productMap.constEnd(); ++it) {
        QString productId = it.key();
        Product* product = it.value();
        
        int inQuantity = inQuantities[productId];
        int outQuantity = outQuantities[productId];
        int balance = product->getQuantity();
        double value = balance * product->getPrice();
        
        reportTable->setItem(row, 0, new QTableWidgetItem(product->getId()));
        reportTable->setItem(row, 1, new QTableWidgetItem(product->getName()));
        reportTable->setItem(row, 2, new QTableWidgetItem(QString::number(inQuantity)));
        reportTable->setItem(row, 3, new QTableWidgetItem(QString::number(outQuantity)));
        reportTable->setItem(row, 4, new QTableWidgetItem(QString::number(balance)));
        reportTable->setItem(row, 5, new QTableWidgetItem(QString::number(value, 'f', 2)));
        
        row++;
    }
    
    reportTable->resizeColumnsToContents();
}

void ReportDialog::exportToCSV() {
    QString fileName = QFileDialog::getSaveFileName(this, "导出CSV文件", "report.csv", "CSV Files (*.csv)");
    if (fileName.isEmpty()) {
        return;
    }
    
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "导出失败", "无法创建文件");
        return;
    }
    
    QTextStream out(&file);
    out.setEncoding(QStringConverter::System);

    out << QString(QByteArray::fromHex("EFBBBF")) << "商品编号,商品名称,入库数量,出库数量,库存余额,库存价值\n";
    
    for (int row = 0; row < reportTable->rowCount(); ++row) {
        for (int col = 0; col < reportTable->columnCount(); ++col) {
            QTableWidgetItem *item = reportTable->item(row, col);
            if (item) {
                out << item->text();
            }
            if (col < reportTable->columnCount() - 1) {
                out << ",";
            }
        }
        out << "\n";
    }
    
    file.close();
    QMessageBox::information(this, "导出成功", "报表已成功导出到: " + fileName);
}