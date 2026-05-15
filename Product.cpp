#include "Product.h"
#include <iostream>
#include <iomanip>
using namespace std;

// --- Electronics Product ---
void ElectronicsProduct::displayDetails() const {
    cout << fixed << setprecision(2);
    cout << "[Electronics] ID: " << productID
        << " | Name: " << name
        << " | Price: $" << price
        << " | Quantity: " << quantity
        << " | Warranty: " << warrantyMonths << " months"
        << " | Seller: " << sellerID << endl;
}

void ElectronicsProduct::applyDiscount(float percentage) {
    price -= price * (percentage / 100.0f);
}

// --- Clothing Product ---
void ClothingProduct::displayDetails() const {
    cout << fixed << setprecision(2);
    cout << "[Clothing] ID: " << productID
        << " | Name: " << name
        << " | Price: $" << price
        << " | Quantity: " << quantity
        << " | Size: " << size
        << " | Material: " << material
        << " | Seller: " << sellerID << endl;
}

void ClothingProduct::applyDiscount(float percentage) {
    price -= price * (percentage / 100.0f);
}

// --- Book Product ---
void BookProduct::displayDetails() const {
    cout << fixed << setprecision(2);
    cout << "[Book] ID: " << productID
        << " | Name: " << name
        << " | Price: $" << price
        << " | Quantity: " << quantity
        << " | Author: " << author
        << " | Pages: " << pages
        << " | Seller: " << sellerID << endl;
}

void BookProduct::applyDiscount(float percentage) {
    price -= price * (percentage / 100.0f);
}
