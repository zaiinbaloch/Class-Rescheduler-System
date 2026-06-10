#include "UserManager.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

UserManager::UserManager() : capacity(10), size(0), filename("users.txt") {
    users = new User[capacity];
    loadUsers();
}

UserManager::~UserManager() {
    saveUsers();
    delete[] users;
}

void UserManager::resizeArray() {
    capacity *= 2;
    User* newUsers = new User[capacity];
    for (int i = 0; i < size; i++) {
        newUsers[i] = users[i];
    }
    delete[] users;
    users = newUsers;
}

string UserManager::trim(const string& str) {
    string result = str;
    while (!result.empty() && (result[0] == ' ' || result[0] == '\t' || result[0] == '\n' || result[0] == '\r')) {
        result.erase(0, 1);
    }
    while (!result.empty() && (result[result.length() - 1] == ' ' || result[result.length() - 1] == '\t' ||
        result[result.length() - 1] == '\n' || result[result.length() - 1] == '\r')) {
        result.erase(result.length() - 1, 1);
    }
    return result;
}

bool UserManager::loadUsers() {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Notice: Could not open users file.\n";
        return false;
    }

    string line;
    while (getline(file, line)) {
        line = trim(line);
        if (line.empty()) continue;

        stringstream ss(line);
        string uname, pass, role;

        getline(ss, uname, '|');
        getline(ss, pass, '|');
        getline(ss, role, '|');

        uname = trim(uname);
        pass = trim(pass);
        role = trim(role);

        if (uname.empty() || pass.empty() || role.empty()) {
            continue;
        }

        if (size >= capacity) {
            resizeArray();
        }
        users[size++] = User(uname, pass, role);
    }
    file.close();
    return true;
}

bool UserManager::saveUsers() {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not save users file!\n";
        return false;
    }

    for (int i = 0; i < size; i++) {
        file << users[i].getUsername() << "|" << users[i].getPassword() << "|" << users[i].getRole() << "\n";
    }
    file.close();
    return true;
}

User* UserManager::authenticateUser(const string& username, const string& password) {
    string trimmedUsername = trim(username);
    string trimmedPassword = trim(password);

    for (int i = 0; i < size; i++) {
        if (users[i].getUsername() == trimmedUsername) {
            if (users[i].authenticate(trimmedPassword)) {
                return &users[i];
            }
            else {
                cout << "SECURITY WARNING: Invalid password for user: " << trimmedUsername << endl;
                return NULL;
            }
        }
    }
    cout << "SECURITY WARNING: User not found: " << trimmedUsername << endl;
    return NULL;
}

bool UserManager::addUser(const string& username, const string& password, const string& role) {
    string trimmedUsername = trim(username);
    string trimmedPassword = trim(password);
    string trimmedRole = trim(role);

    if (trimmedRole != "admin" && trimmedRole != "teacher" && trimmedRole != "student") {
        cout << "Error: Invalid role! Must be admin, teacher, or student.\n";
        return false;
    }

    for (int i = 0; i < size; i++) {
        if (users[i].getUsername() == trimmedUsername) {
            return false;
        }
    }

    if (size >= capacity) {
        resizeArray();
    }

    users[size++] = User(trimmedUsername, trimmedPassword, trimmedRole);
    saveUsers();
    return true;
}