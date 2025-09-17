#include "inventorymanager.h"
#include <algorithm>

InventoryManager::InventoryManager() {}

bool InventoryManager::addProduct(const Product &product) {
    if (findProduct(product.getId()) != nullptr) {
        return false;
    }
    products.append(product);
    return true;
}

bool InventoryManager::removeProduct(const QString &id) {
    for (auto it = products.begin(); it != products.end(); ++it) {
        if (it->getId() == id) {
            products.erase(it);
            return true;
        }
    }
    return false;
}

bool InventoryManager::updateProduct(const Product &updatedProduct) {
    for (auto &product : products) {
        if (product.getId() == updatedProduct.getId()) {
            product = updatedProduct;
            return true;
        }
    }
    return false;
}

Product* InventoryManager::findProduct(const QString &id) {
    for (auto &product : products) {
        if (product.getId() == id) {
            return &product;
        }
    }
    return nullptr;
}

QVector<Product> InventoryManager::getAllProducts() const {
    return products;
}

QVector<Product> InventoryManager::searchProducts(const QString &keyword) const {
    QVector<Product> result;
    for (const auto &product : products) {
        if (product.getId().contains(keyword, Qt::CaseInsensitive) ||
            product.getName().contains(keyword, Qt::CaseInsensitive) ||
            product.getSpecification().contains(keyword, Qt::CaseInsensitive) ||
            product.getSupplier().contains(keyword, Qt::CaseInsensitive)) {
            result.append(product);
        }
    }
    return result;
}

QVector<Product> InventoryManager::getLowStockProducts() const {
    QVector<Product> result;
    for (const auto &product : products) {
        if (product.isLowStock()) {
            result.append(product);
        }
    }
    return result;
}

bool InventoryManager::stockIn(const QString &id, int quantity, const QString &handler, const QDate &date) {
    Product* product = findProduct(id);
    if (product == nullptr) {
        return false;
    }
    
    int newQuantity = product->getQuantity() + quantity;
    product->setQuantity(newQuantity);
    
    Transaction transaction;
    transaction.productId = id;
    transaction.type = "IN";
    transaction.quantity = quantity;
    transaction.date = date;
    transaction.handler = handler;
    transaction.department = "";
    transactions.append(transaction);
    
    return true;
}

bool InventoryManager::stockOut(const QString &id, int quantity, const QString &department, const QDate &date) {
    Product* product = findProduct(id);
    if (product == nullptr || product->getQuantity() < quantity) {
        return false;
    }
    
    int newQuantity = product->getQuantity() - quantity;
    product->setQuantity(newQuantity);
    
    Transaction transaction;
    transaction.productId = id;
    transaction.type = "OUT";
    transaction.quantity = quantity;
    transaction.date = date;
    transaction.handler = "";
    transaction.department = department;
    transactions.append(transaction);
    
    return true;
}

QVector<InventoryManager::Transaction> InventoryManager::getTransactions() const {
    return transactions;
}

QVector<InventoryManager::Transaction> InventoryManager::getTransactionsByDate(const QDate &startDate, const QDate &endDate) const {
    QVector<Transaction> result;
    for (const auto &transaction : transactions) {
        if (transaction.date >= startDate && transaction.date <= endDate) {
            result.append(transaction);
        }
    }
    return result;
}