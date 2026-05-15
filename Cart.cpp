#include "Cart.h"
#include <iostream>
using namespace std;

Cart::Cart() {
    itemCount = 0;
}

bool Cart::addProduct(Product* product, int quantity) {
    if (itemCount >= MAX_CART_ITEMS) {
        cout << "Cart is full.\n";
        return false;
    }

    for (int i = 0; i < itemCount; i++) {
        if (items[i].product->getID() == product->getID()) {
            items[i].quantity += quantity;
            cout << "Updated quantity of product in cart.\n";
            return true;
        }
    }

    items[itemCount].product = product;
    items[itemCount].quantity = quantity;
    itemCount++;
    cout << "Product added to cart.\n";
    return true;
}

bool Cart::removeProduct(int productID) {
    for (int i = 0; i < itemCount; i++) {
        if (items[i].product->getID() == productID) {
            for (int j = i; j < itemCount - 1; j++) {
                items[j] = items[j + 1];
            }
            itemCount--;
            cout << "Product removed from cart.\n";
            return true;
        }
    }
    cout << "Product not found in cart.\n";
    return false;
}

void Cart::viewCart() const {
    if (itemCount == 0) {
        cout << "Cart is empty.\n";
        return;
    }

    cout << "\n--- Cart Contents ---\n";
    for (int i = 0; i < itemCount; i++) {
        items[i].product->displayDetails();
        cout << "Quantity: " << items[i].quantity << endl;
        cout << "----------------------\n";
    }
    cout << "Total Amount: $" << getTotal() << endl;
}

float Cart::getTotal() const {
    float total = 0;
    for (int i = 0; i < itemCount; i++) {
        total += items[i].product->getPrice() * items[i].quantity;
    }
    return total;
}

void Cart::clearCart() {
    itemCount = 0;
    cout << "Cart cleared.\n";
}

int Cart::getItemCount() const {
    return itemCount;
}
