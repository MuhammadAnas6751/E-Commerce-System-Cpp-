#ifndef USER_H
#define USER_H

#include <iostream>
#include <cstring>
using namespace std;

const int MAX_USERNAME = 30;
const int MAX_PASSWORD = 20;
const int MAX_ROLE = 10;

class User {
protected:
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    char role[MAX_ROLE];

public:
    User() {}
    User(const char* uname, const char* pwd, const char* r) {
        strcpy(username, uname);
        strcpy(password, pwd);
        strcpy(role, r);
    }

    virtual void displayMenu() = 0;

    const char* getUsername() const { return username; }
    const char* getRole() const { return role; }

    bool checkPassword(const char* pwd) const {
        return strcmp(password, pwd) == 0;
    }

    virtual void displayProfile() const {
        cout << "Username: " << username << "\\nRole: " << role << endl;
    }

    virtual ~User() {}
};

class Admin : public User {
public:
    Admin(const char* uname, const char* pwd) : User(uname, pwd, "Admin") {}
    void displayMenu();
};

class Seller : public User {
public:
    Seller(const char* uname, const char* pwd) : User(uname, pwd, "Seller") {}
    void displayMenu();
};

class Buyer : public User {
public:
    Buyer(const char* uname, const char* pwd) : User(uname, pwd, "Buyer") {}
    void displayMenu();
};

#endif
