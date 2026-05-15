#include <iostream>
#include <cstring>
#include "AuthSystem.h"
#include "Cart.h"
#include "Order.h"
#include "FileManager.h"
#include "Product.h"
using namespace std;

Product* products[MAX_PRODUCTS];
int productCount = 0;

Order orders[MAX_ORDERS];
int orderCount = 0;

AuthSystem auth;

Product* findProductByID(int id) {
    for (int i = 0; i < productCount; i++) {
        if (products[i]->getID() == id) {
            return products[i];
        }
    }
    return NULL;
}

void buyerFlow(Buyer* buyer) {
    Cart cart;
    int choice;

    do {
        buyer->displayMenu();
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "\n--- Product Catalog ---\n";
            for (int i = 0; i < productCount; i++) {
                products[i]->displayDetails();
                cout << "---------------------\n";
            }
        }
        else if (choice == 2) {
            int pid, qty;
            cout << "Enter Product ID: ";
            cin >> pid;
            cout << "Enter Quantity: ";
            cin >> qty;

            Product* p = findProductByID(pid);
            if (p && p->getQuantity() >= qty) {
                cart.addProduct(p, qty);
            }
            else {
                cout << "Invalid product or insufficient stock.\n";
            }
        }
        else if (choice == 3) {
            cart.viewCart();
        }
        else if (choice == 4) {
            if (cart.getItemCount() == 0) {
                cout << "Cart is empty.\n";
                continue;
            }

            Order order;
            order.setOrderID(1000 + orderCount);
            order.setBuyerUsername(buyer->getUsername());
            order.generateDate();
            order.setStatus("Pending");

            for (int i = 0; i < cart.getItemCount(); i++) {
                Product* p = cart.items[i].product;
                int qty = cart.items[i].quantity;

                p->reduceQuantity(qty);
                order.addItem(p, qty);
            }

            order.calculateTotal();
            orders[orderCount++] = order;

            cout << "\nOrder placed successfully!\n";
            order.displayOrder();
            cart.clearCart();
        }

    } while (choice != 0);
}

void sellerFlow(Seller* seller) {
    int choice;

    do {
        seller->displayMenu();
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int id, qty;
            float price;
            char name[50], type[20];

            cout << "Enter Product ID: ";
            cin >> id;
            cout << "Enter Product Name: ";
            cin >> name;
            cout << "Enter Type (Electronics/Clothing/Book): ";
            cin >> type;
            cout << "Enter Price: ";
            cin >> price;
            cout << "Enter Quantity: ";
            cin >> qty;

            if (strcmp(type, "Electronics") == 0) {
                int warranty;
                cout << "Enter Warranty Months: ";
                cin >> warranty;
                products[productCount++] = new ElectronicsProduct(id, name, price, qty, seller->getUsername(), warranty);
            }
            else if (strcmp(type, "Clothing") == 0) {
                char size[10], material[20];
                cout << "Enter Size: ";
                cin >> size;
                cout << "Enter Material: ";
                cin >> material;
                products[productCount++] = new ClothingProduct(id, name, price, qty, seller->getUsername(), size, material);
            }
            else if (strcmp(type, "Book") == 0) {
                char author[30];
                int pages;
                cout << "Enter Author: ";
                cin >> author;
                cout << "Enter Pages: ";
                cin >> pages;
                products[productCount++] = new BookProduct(id, name, price, qty, seller->getUsername(), author, pages);
            }
            cout << "Product added.\n";
        }

    } while (choice != 0);
}

void adminFlow(Admin* admin) {
    int choice;

    do {
        admin->displayMenu();
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            auth.displayAllUsers();
        }
        else if (choice == 2) {
            cout << "--- Approved Products ---\n";
            for (int i = 0; i < productCount; i++) {
                products[i]->displayDetails();
            }
        }
        else if (choice == 3) {
            cout << "--- Sales Reports ---\n";
            for (int i = 0; i < orderCount; i++) {
                orders[i].displayOrder();
            }
        }

    } while (choice != 0);
}

int main() {
    auth.loadUsersFromFile("users.txt");
    productCount = FileManager::loadProducts("products.txt", products);
    orderCount = FileManager::loadOrders("orders.txt", orders);

    int choice;
    do {
        cout << "\n1. Register\n2. Login\n0. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            char uname[30], pwd[20], role[10];
            cout << "Enter Username: "; cin >> uname;
            cout << "Enter Password: "; cin >> pwd;
            cout << "Enter Role (Admin/Seller/Buyer): "; cin >> role;
            auth.registerUser(uname, pwd, role);
        }

        else if (choice == 2) {
            char uname[30], pwd[20];
            cout << "Enter Username: "; cin >> uname;
            cout << "Enter Password: "; cin >> pwd;

            User* user = auth.login(uname, pwd);
            if (user) {
                if (strcmp(user->getRole(), "Admin") == 0)
                    adminFlow((Admin*)user);
                else if (strcmp(user->getRole(), "Seller") == 0)
                    sellerFlow((Seller*)user);
                else
                    buyerFlow((Buyer*)user);
            }
        }

    } while (choice != 0);

    auth.saveUsersToFile("users.txt");
    FileManager::saveProducts("products.txt", products, productCount);
    FileManager::saveOrders("orders.txt", orders, orderCount);

    cout << "System exited. Goodbye!\n";
    return 0;
}
