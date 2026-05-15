#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Product.h"
#include "Order.h"

const int MAX_PRODUCTS = 100;
const int MAX_ORDERS = 100;

class FileManager {
public:
    static int loadProducts(const char* filename, Product* products[]);
    static void saveProducts(const char* filename, Product* products[], int count);

    static int loadOrders(const char* filename, Order orders[]);
    static void saveOrders(const char* filename, Order orders[], int count);
};

#endif
