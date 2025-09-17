#include "product.h"

Product::Product() : id(""), name(""), specification(""), price(0.0), supplier(""), quantity(0), minStock(10) {
    lastUpdated = QDate::currentDate();
}

Product::Product(const QString &id, const QString &name, const QString &specification, 
                 double price, const QString &supplier, int quantity, int minStock) 
    : id(id), name(name), specification(specification), price(price), 
      supplier(supplier), quantity(quantity), minStock(minStock) {
    lastUpdated = QDate::currentDate();
}

QString Product::getId() const { 
    return id; 
}

QString Product::getName() const { 
    return name; 
}

QString Product::getSpecification() const { 
    return specification; 
}

double Product::getPrice() const { 
    return price; 
}

QString Product::getSupplier() const { 
    return supplier; 
}

int Product::getQuantity() const { 
    return quantity; 
}

int Product::getMinStock() const { 
    return minStock; 
}

QDate Product::getLastUpdated() const { 
    return lastUpdated; 
}

void Product::setId(const QString &id) { 
    this->id = id; 
}

void Product::setName(const QString &name) { 
    this->name = name; 
}

void Product::setSpecification(const QString &specification) { 
    this->specification = specification; 
}

void Product::setPrice(double price) { 
    this->price = price; 
}

void Product::setSupplier(const QString &supplier) { 
    this->supplier = supplier; 
}

void Product::setQuantity(int quantity) { 
    this->quantity = quantity; 
    lastUpdated = QDate::currentDate(); 
}

void Product::setMinStock(int minStock) { 
    this->minStock = minStock; 
}

void Product::setLastUpdated(const QDate &date) { 
    this->lastUpdated = date; 
}

bool Product::isLowStock() const { 
    return quantity <= minStock; 
}