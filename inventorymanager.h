#ifndef INVENTORYMANAGER_H
#define INVENTORYMANAGER_H

#include "product.h"
#include <QVector>
#include <QString>
#include <QDate>

class InventoryManager {
public:
    InventoryManager();

    bool addProduct(const Product &product);
    bool removeProduct(const QString &id);
    bool updateProduct(const Product &product);
    Product* findProduct(const QString &id);
    QVector<Product> getAllProducts() const;
    QVector<Product> searchProducts(const QString &keyword) const;
    QVector<Product> getLowStockProducts() const;

    bool stockIn(const QString &id, int quantity, const QString &handler, const QDate &date);
    bool stockOut(const QString &id, int quantity, const QString &department, const QDate &date);
    
    struct Transaction {
        QString productId;
        QString type; // "IN" or "OUT"
        int quantity;
        QDate date;
        QString handler; // For stock in
        QString department; // For stock out
    };
    
    QVector<Transaction> getTransactions() const;
    QVector<Transaction> getTransactionsByDate(const QDate &startDate, const QDate &endDate) const;

private:
    QVector<Product> products;
    QVector<Transaction> transactions;
};

#endif // INVENTORYMANAGER_H