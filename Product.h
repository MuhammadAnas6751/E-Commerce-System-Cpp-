#ifndef PRODUCT_H
#define PRODUCT_H

#include <iostream>
#include <cstring>
using namespace std;

const int MAX_NAME = 50;
const int MAX_CATEGORY = 20;
const int MAX_SELLER_ID = 30;

// Base Product Class
class Product {
protected:
    int productID;
    char name[MAX_NAME];
    char category[MAX_CATEGORY];
    float price;
    int quantity;
    char sellerID[MAX_SELLER_ID];

public:
    Product() {}

    Product(int id, const char* n, const char* cat, float p, int q, const char* sID) {
        productID = id;
        strncpy(name, n, MAX_NAME);
        strncpy(category, cat, MAX_CATEGORY);
        price = p;
        quantity = q;
        strncpy(sellerID, sID, MAX_SELLER_ID);
    }

    virtual void displayDetails() const = 0;
    virtual void applyDiscount(float percentage) = 0;

    int getID() const { return productID; }
    const char* getName() const { return name; }
    const char* getCategory() const { return category; }
    float getPrice() const { return price; }
    int getQuantity() const { return quantity; }
    const char* getSellerID() const { return sellerID; }

    void reduceQuantity(int qty) { quantity -= qty; }

    virtual ~Product() {}
};

// --- Electronics Product ---
class ElectronicsProduct : public Product {
    int warrantyMonths;

public:
    ElectronicsProduct(int id, const char* n, float p, int q, const char* sID, int warranty)
        : Product(id, n, "Electronics", p, q, sID), warrantyMonths(warranty) {
    }

    int getWarrantyMonths() const { return warrantyMonths; }

    void displayDetails() const;
    void applyDiscount(float percentage);
};

// --- Clothing Product ---
class ClothingProduct : public Product {
    char size[10];
    char material[20];

public:
    ClothingProduct(int id, const char* n, float p, int q, const char* sID, const char* sz, const char* mat)
        : Product(id, n, "Clothing", p, q, sID) {
        strncpy(size, sz, 10);
        strncpy(material, mat, 20);
    }

    const char* getSize() const { return size; }
    const char* getMaterial() const { return material; }

    void displayDetails() const;
    void applyDiscount(float percentage);
};

// --- Book Product ---
class BookProduct : public Product {
    char author[30];
    int pages;

public:
    BookProduct(int id, const char* n, float p, int q, const char* sID, const char* auth, int pg)
        : Product(id, n, "Book", p, q, sID), pages(pg) {
        strncpy(author, auth, 30);
    }

    const char* getAuthor() const { return author; }
    int getPages() const { return pages; }

    void displayDetails() const;
    void applyDiscount(float percentage);
};

#endif
