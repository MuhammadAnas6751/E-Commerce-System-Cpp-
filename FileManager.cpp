#include "FileManager.h"
#include <fstream>
#include <iostream>
#include <cstring>

using namespace std;

// ========== PRODUCT ==========
int FileManager::loadProducts(const char* filename, Product* products[]) {
    ifstream file(filename);
    if (!file) {
        cout << "No product file found.\n";
        return 0;
    }

    int count = 0;
    while (count < MAX_PRODUCTS) {
        char type[20];
        file >> type;
        if (file.eof()) break;

        int id, qty;
        float price;
        char name[50], sellerID[30];

        file >> id >> name >> price >> qty >> sellerID;

        if (file.fail()) break;

        if (strcmp(type, "Electronics") == 0) {
            int warranty;
            file >> warranty;
            if (file.fail()) break;
            products[count++] = new ElectronicsProduct(id, name, price, qty, sellerID, warranty);
        }
        else if (strcmp(type, "Clothing") == 0) {
            char size[10], material[20];
            file >> size >> material;
            if (file.fail()) break;
            products[count++] = new ClothingProduct(id, name, price, qty, sellerID, size, material);
        }
        else if (strcmp(type, "Book") == 0) {
            char author[30];
            int pages;
            file >> author >> pages;
            if (file.fail()) break;
            products[count++] = new BookProduct(id, name, price, qty, sellerID, author, pages);
        }
        else {
            cout << "Unknown product type: " << type << ", skipping...\n";
            file.ignore(256, '\n');
            continue;
        }
    }

    file.close();
    return count;
}

void FileManager::saveProducts(const char* filename, Product* products[], int count) {
    ofstream file(filename);
    if (!file) {
        cout << "Unable to save product file.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        const char* type = products[i]->getCategory();
        file << type << " "
            << products[i]->getID() << " "
            << products[i]->getName() << " "
            << products[i]->getPrice() << " "
            << products[i]->getQuantity() << " "
            << products[i]->getSellerID();

        if (strcmp(type, "Electronics") == 0) {
            ElectronicsProduct* ep = (ElectronicsProduct*)products[i];
            file << " " << ep->getWarrantyMonths();
        }
        else if (strcmp(type, "Clothing") == 0) {
            ClothingProduct* cp = (ClothingProduct*)products[i];
            file << " " << cp->getSize() << " " << cp->getMaterial();
        }
        else if (strcmp(type, "Book") == 0) {
            BookProduct* bp = (BookProduct*)products[i];
            file << " " << bp->getAuthor() << " " << bp->getPages();
        }

        file << "\n";
    }

    file.close();
}

// ========== ORDER ==========
int FileManager::loadOrders(const char* filename, Order orders[]) {
    ifstream file(filename);
    if (!file) {
        cout << "No order file found.\n";
        return 0;
    }

    int count = 0;
    while (count < MAX_ORDERS) {
        int id, itemCount;
        char buyer[30], status[20], date[30];

        file >> id >> buyer >> status >> date >> itemCount;
        if (file.fail()) break;

        orders[count].setOrderID(id);
        orders[count].setBuyerUsername(buyer);
        orders[count].setStatus(status);
        strcpy(orders[count].date, date);

        for (int i = 0; i < itemCount; i++) {
            int pid, qty;
            char pname[50];
            float price;

            file >> pid >> pname >> price >> qty;
            if (file.fail()) break;

            OrderItem item;
            item.productID = pid;
            strcpy(item.productName, pname);
            item.price = price;
            item.quantity = qty;

            orders[count].items[i] = item;
        }

        orders[count].calculateTotal();
        count++;
    }

    file.close();
    return count;
}

void FileManager::saveOrders(const char* filename, Order orders[], int count) {
    ofstream file(filename);
    if (!file) {
        cout << "Unable to save order file.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        file << orders[i].getOrderID() << " "
            << orders[i].getBuyerUsername() << " "
            << orders[i].getStatus() << " "
            << orders[i].date << " "
            << orders[i].getItemCount() << "\n";

        for (int j = 0; j < orders[i].getItemCount(); j++) {
            OrderItem item = orders[i].items[j];
            file << item.productID << " "
                << item.productName << " "
                << item.price << " "
                << item.quantity << "\n";
        }
    }

    file.close();
}
