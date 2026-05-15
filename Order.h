#ifndef ORDER_H
#define ORDER_H

#include "Product.h"
#include <ctime>
#include <iostream>
#include <cstring>
using namespace std;

const int MAX_ORDER_ITEMS = 20;

struct OrderItem {
    int productID;
    char productName[50];
    float price;
    int quantity;
};

class Order {
private:
    int orderID;
    char buyerUsername[30];
    int itemCount;
    float totalAmount;
    char status[20]; // e.g., "Pending", "Shipped"

public:
    OrderItem items[MAX_ORDER_ITEMS];
    char date[30]; // expose for access

    Order();

    void setOrderID(int id);
    void setBuyerUsername(const char* username);
    void setStatus(const char* stat);
    void addItem(Product* product, int quantity);
    void calculateTotal();
    void generateDate();

    void displayOrder() const;
    int getOrderID() const;
    const char* getBuyerUsername() const;
    const char* getStatus() const;
    const char* getDate() const { return date; }

    float getTotalAmount() const;
    int getItemCount() const { return itemCount; }
};

#endif
