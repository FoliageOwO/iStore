#ifndef TESTDATA_H
#define TESTDATA_H

#include <QVector>
#include <QDate>
#include "product.h"
#include "inventorymanager.h"

class TestData
{
public:
    static QVector<Product> generateProducts();
    static void initializeInventory(InventoryManager *manager);

private:
    static QString getRandomProductName();
    static QString getRandomSpecification();
    static QString getRandomSupplier();
    static double getRandomPrice();
    static int getRandomQuantity();
    static int getRandomMinStock();
};

#endif // TESTDATA_H