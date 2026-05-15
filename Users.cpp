#include "Users.h"
#include <iostream>
using namespace std;

void Admin::displayMenu() {
    cout << "\n[Admin Menu]\n";
    cout << "1. View Users\n2. Approve Products\n3. View Reports\n0. Logout\n";
}

void Seller::displayMenu() {
    cout << "\n[Seller Menu]\n";
    cout << "1. Add Product\n2. Update Product\n3. Delete Product\n4. View Orders\n0. Logout\n";
}

void Buyer::displayMenu() {
    cout << "\n[Buyer Menu]\n";
    cout << "1. Browse Products\n2. Add to Cart\n3. View Cart\n4. Checkout\n0. Logout\n";
}
