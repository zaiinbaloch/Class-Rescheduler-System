#ifndef USERMANAGER_H
#define USERMANAGER_H

#include "User.h"
#include <string>

using namespace std;

class UserManager {
private:
    User* users;
    int capacity;
    int size;
    string filename;

    void resizeArray();
    string trim(const string& str);
    bool saveUsers();

public:
    UserManager();
    ~UserManager();

    bool loadUsers();
    User* authenticateUser(const string& username, const string& password);
    bool addUser(const string& username, const string& password, const string& role);
};

#endif