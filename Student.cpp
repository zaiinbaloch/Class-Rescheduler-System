#include "Student.h"
#include <iostream>

using namespace std;

Student::Student(const string& uname, SchedulerManager& sched)
    : username(uname), scheduler(sched) {
}

int Student::getIntInput(const string& prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cout << "Invalid input. Please enter a number.\n" << prompt;
        cin.clear();
        string discard;
        getline(cin, discard);
    }
    return value;
}

void Student::menu() {
    int choice;
    while (true) {
        cout << "\n------------------------------------"
            << "\nStudent Menu :"
            << "\n\t1. View Schedule"
            << "\n\t2. Search Class by Subject"
            << "\n\t3. Search Class by Time"
            << "\n\t4.Logout"
            << "\n------------------------------------";
		cout << "\nEnter choice: ";
        cin>>choice;

        switch (choice) {
        case 1:
            scheduler.viewSchedule();
            break;
        case 2:
        {
            string subj;
            cin.ignore(); 
            cout << "Enter Subject: ";
            getline(cin, subj);
            scheduler.searchClassBySubject(subj);
            break;
        }
        case 3:
        {
            string time;
            cin.ignore();
            cout << "Enter Time: ";
            getline(cin, time);
            scheduler.searchClassByTime(time);
            break;
        }
        case 4:
            return;
        default:
            cout << "Invalid option. Try again.\n";
        }
    }
}
