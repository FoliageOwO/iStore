#ifndef PRODUCT_H
#define PRODUCT_H

#include <QString>
#include <QDate>
#include <QVector>

class Product {
public:
    Product();
    Product(const QString &id, const QString &name, const QString &specification, 
            double price, const QString &supplier, int quantity, int minStock = 10);

    QString getId() const;
    QString getName() const;
    QString getSpecification() const;
    double getPrice() const;
    QString getSupplier() const;
    int getQuantity() const;
    int getMinStock() const;
    QDate getLastUpdated() const;

    void setId(const QString &id);
    void setName(const QString &name);
    void setSpecification(const QString &specification);
    void setPrice(double price);
    void setSupplier(const QString &supplier);
    void setQuantity(int quantity);
    void setMinStock(int minStock);
    void setLastUpdated(const QDate &date);

    bool isLowStock() const;

private:
    QString id;
    QString name;
    QString specification;
    double price;
    QString supplier;
    int quantity;
    int minStock;
    QDate lastUpdated;
};

#endif // PRODUCT_H