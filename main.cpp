#include <iostream>
#include<windows.h>
#include "UserManager.h"
#include "Admin.h"
#include "Teacher.h"
#include "Student.h"

using namespace std;

enum RoleType { ROLE_ADMIN = 1, ROLE_TEACHER, ROLE_STUDENT, ROLE_INVALID };
void loading(string a);
RoleType getRoleType(const string& role) {
    if (role == "admin") return ROLE_ADMIN;
    if (role == "teacher") return ROLE_TEACHER;
    if (role == "student") return ROLE_STUDENT;
    return ROLE_INVALID;
}

User* login(const string& username, const string& password, UserManager& userManager) {
    return userManager.authenticateUser(username, password);
}

int main() {
    UserManager userManager;
    SchedulerManager scheduler;
    PriorityQueueClass priorityQueue;
    scheduler.loadFromFile();
    userManager.loadUsers();

    User* currentUser = NULL;
    int choice;

    while (true) {
        cout << "\n-------------------------------------------";
        cout << "\nClassroom Scheduling System :"
            << "\n\t1. Login"
            << "\n\t2. Exit"
            << "\n-------------------------------------------";
        cout << "\nEnter choice : ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(); 
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        cin.ignore();  // clear newline after choice input

        switch (choice) {
        case 1:
        {
            string username, password;
            cout << "Username: ";
            getline(cin, username);
            cout << "Password: ";
            getline(cin, password);

            currentUser = login(username, password, userManager);

            if (currentUser != NULL) {
                cout << "\nLogin successful as " << currentUser->getRole() << "!\n";

                switch (getRoleType(currentUser->getRole())) {
                case ROLE_ADMIN:
                {
                    Admin admin(currentUser->getUsername(), scheduler, priorityQueue, userManager);
                    loading("Loading Menu");
                    admin.menu();
					system("cls");
                    break;
                }
                case ROLE_TEACHER:
                {
                    Teacher teacher(currentUser->getUsername(), scheduler, priorityQueue);
                    loading("Loading Menu");
                    teacher.menu();
					system("cls");
                    break;
                }
                case ROLE_STUDENT:
                {
                    Student student(currentUser->getUsername(), scheduler);
                    loading("Loading Menu");
                    student.menu();
					system("cls");
                    break;
                }
                default:
                    cout << "Error: Unknown role '" << currentUser->getRole() << "'!\n";
                }
                loading("Logging out");
                cout << "\nLogged out successfully.\n";
                currentUser = NULL;
            }
            else {
                cout << "\nInvalid credentials! Try again.\n";
            }
            break;
        }
        case 2:
        {
            char confirm;
            cout << "Are you sure you want to exit? (y/n): ";
            cin >> confirm;
            if (tolower(confirm) == 'y') {
                loading("Exiting");
                return 0;
            }
            cin.ignore(); 
            break;
        }
        default:
            cout << "Invalid option. Try again.\n";
        }
    }
    return 0;
}

void loading(string a) {
    for (int i = 0; i < 3; i++) {
        cout << a;
        for (int j = 0; j < 3; j++) {
            cout << ".";
            Sleep(500);
        }
        system("cls");
    }
}