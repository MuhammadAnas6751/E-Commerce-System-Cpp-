#include "Order.h"
#include <cstring>
#include <iomanip>

Order::Order() {
    orderID = 0;
    itemCount = 0;
    totalAmount = 0.0f;
    strcpy(status, "Pending");
    strcpy(date, "");
    strcpy(buyerUsername, "Unknown");
}

void Order::setOrderID(int id) {
    orderID = id;
}

void Order::setBuyerUsername(const char* username) {
    strncpy(buyerUsername, username, 30);
}

void Order::setStatus(const char* stat) {
    strncpy(status, stat, 20);
}

void Order::addItem(Product* product, int quantity) {
    if (itemCount >= MAX_ORDER_ITEMS) {
        cout << "Too many items in order.\n";
        return;
    }
    items[itemCount].productID = product->getID();
    strncpy(items[itemCount].productName, product->getName(), 50);
    items[itemCount].price = product->getPrice();
    items[itemCount].quantity = quantity;
    itemCount++;
}

void Order::calculateTotal() {
    totalAmount = 0.0f;
    for (int i = 0; i < itemCount; i++) {
        totalAmount += items[i].price * items[i].quantity;
    }
}

void Order::generateDate() {
    time_t now = time(0);
    tm* localTime = localtime(&now);
    strftime(date, 30, "%Y-%m-%d %H:%M:%S", localTime);
}

void Order::displayOrder() const {
    cout << "\n--- Order ID: " << orderID << " ---\n";
    cout << "Buyer: " << buyerUsername << endl;
    cout << "Date: " << date << endl;
    cout << "Status: " << status << endl;

    for (int i = 0; i < itemCount; i++) {
        cout << "- " << items[i].productName
            << " | Price: $" << fixed << setprecision(2) << items[i].price
            << " | Quantity: " << items[i].quantity << endl;
    }

    cout << "Total: $" << fixed << setprecision(2) << totalAmount << endl;
    cout << "---------------------------\n";
}

int Order::getOrderID() const {
    return orderID;
}

const char* Order::getBuyerUsername() const {
    return buyerUsername;
}

const char* Order::getStatus() const {
    return status;
}

float Order::getTotalAmount() const {
    return totalAmount;
}
