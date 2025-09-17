#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidgetItem>
#include "inventorymanager.h"
#include "productdialog.h"
#include "stockdialog.h"
#include "reportdialog.h"
#include "testdata.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Product management slots
    void on_addProductButton_clicked();
    void on_editProductButton_clicked();
    void on_deleteProductButton_clicked();
    void on_searchButton_clicked();
    void on_productTable_itemDoubleClicked(QTableWidgetItem *item);
    
    // Stock operation slots
    void on_stockInButton_clicked();
    void on_stockOutButton_clicked();
    void on_filterButton_clicked();
    
    // Report slots
    void on_generateReportButton_clicked();

private:
    Ui::MainWindow *ui;
    InventoryManager *inventoryManager;
    
    void setupUI();
    void setupConnections();
    void loadProducts();
    void loadTransactions();
    void updateStatistics();
    void updateLowStockWarning();
    void showLowStockWarning();
    
    // 辅助函数
    QString addCommas(const QString &str);
};

#endif // MAINWINDOW_H