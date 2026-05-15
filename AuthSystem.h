#ifndef AUTHSYSTEM_H
#define AUTHSYSTEM_H

#include "Users.h"

const int MAX_USERS = 50;

class AuthSystem {
private:
    User* users[MAX_USERS];
    int userCount;

public:
    AuthSystem();

    void loadUsersFromFile(const char* filename);
    void saveUsersToFile(const char* filename);

    bool registerUser(const char* username, const char* password, const char* role);
    User* login(const char* username, const char* password);

    void displayAllUsers() const;

    ~AuthSystem();
};

#endif
