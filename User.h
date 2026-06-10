#ifndef USER_H
#define USER_H

#include <string>

using namespace std;

class User {
private:
    string username;
    string password;
    string role;

public:
    User();
    User(const string& uname, const string& pass, const string& role);

    bool authenticate(const string& pass) const;
    string getRole() const;
    string getUsername() const;
    string getPassword() const;
};

#endif