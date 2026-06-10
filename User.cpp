#include "User.h"

using namespace std;

User::User() : username(""), password(""), role("") {}

User::User(const string& uname, const string& pass, const string& role)
    : username(uname), password(pass), role(role) {
}

bool User::authenticate(const string& pass) const {
    return password == pass;
}

string User::getRole() const { return role; }
string User::getUsername() const { return username; }
string User::getPassword() const { return password; }