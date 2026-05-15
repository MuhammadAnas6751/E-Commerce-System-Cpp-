#include "AuthSystem.h"
#include <fstream>
#include <iostream>
#include <cstring>
using namespace std;

AuthSystem::AuthSystem() {
    userCount = 0;
}

void AuthSystem::loadUsersFromFile(const char* filename) {
    ifstream file(filename);
    if (!file) return;

    char uname[30], pwd[20], role[10];
    while (file >> uname >> pwd >> role && userCount < MAX_USERS) {
        if (strcmp(role, "Admin") == 0)
            users[userCount] = new Admin(uname, pwd);
        else if (strcmp(role, "Seller") == 0)
            users[userCount] = new Seller(uname, pwd);
        else
            users[userCount] = new Buyer(uname, pwd);
        userCount++;
    }
    file.close();
}

void AuthSystem::saveUsersToFile(const char* filename) {
    ofstream file(filename);
    for (int i = 0; i < userCount; i++) {
        file << users[i]->getUsername() << " pass " << users[i]->getRole() << endl;
    }
    file.close();
}

bool AuthSystem::registerUser(const char* username, const char* password, const char* role) {
    if (userCount >= MAX_USERS) return false;
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i]->getUsername(), username) == 0) return false;
    }
    if (strcmp(role, "Admin") == 0)
        users[userCount] = new Admin(username, password);
    else if (strcmp(role, "Seller") == 0)
        users[userCount] = new Seller(username, password);
    else
        users[userCount] = new Buyer(username, password);
    userCount++;
    return true;
}

User* AuthSystem::login(const char* username, const char* password) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i]->getUsername(), username) == 0 &&
            users[i]->checkPassword(password)) {
            return users[i];
        }
    }
    return NULL;
}

void AuthSystem::displayAllUsers() const {
    for (int i = 0; i < userCount; i++) {
        users[i]->displayProfile();
    }
}

AuthSystem::~AuthSystem() {
    for (int i = 0; i < userCount; i++) {
        delete users[i];
    }
}
