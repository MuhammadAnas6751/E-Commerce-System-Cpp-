#ifndef CART_H
#define CART_H

#include "Product.h"
#include <iostream>
using namespace std;

const int MAX_CART_ITEMS = 20;

struct CartItem {
    Product* product;
    int quantity;
};

class Cart {
public:
    CartItem items[MAX_CART_ITEMS];
    int itemCount;

public:
    Cart();

    bool addProduct(Product* product, int quantity);
    bool removeProduct(int productID);
    void viewCart() const;
    float getTotal() const;
    void clearCart();
    int getItemCount() const { return itemCount; }

    const CartItem* getItems() const { return items; }
};

#endif
