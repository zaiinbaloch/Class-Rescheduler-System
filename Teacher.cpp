#include "Teacher.h"
#include <iostream>

using namespace std;

Teacher::Teacher(const string& uname, SchedulerManager& sched, PriorityQueueClass& pq)
    : username(uname), scheduler(sched), priorityQueue(pq) {
}

int Teacher::getIntInput(const string& prompt) {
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

void Teacher::menu() {
    int choice;
    while (true) {
        cout << "\n------------------------------------------";
        cout << "\nTeacher Menu :"
            << "\n\t1. View Schedule"
            << "\n\t2. Request Reschedule"
            << "\n\t3. Search Class by Subject"
            << "\n\t4. Search Class by Time"
            << "\n\t5. Logout"
            << "\n------------------------------------------";
        cout << "\nEnter choice: ";

        cin>>choice;

        switch (choice) {
        case 1:
            scheduler.viewSchedule();
            break;
        case 2:
        {
            int id, priority;
            string newTime, newRoom;

            id = getIntInput("Enter Class ID: ");
            cin.ignore();  // clear newline before getline

            cout << "Enter New Time (e.g., 10:00-11:00): ";
            getline(cin, newTime);

            cout << "Enter New Room: ";
            getline(cin, newRoom);

            priority = getIntInput("Enter Priority: ");

            priorityQueue.enqueue(id, newTime, newRoom, priority);
            break;
        }
        case 3:
        {
            string subj;
            cin.ignore();
            cout << "Enter Subject: ";
            getline(cin, subj);
            scheduler.searchClassBySubject(subj);
            break;
        }
        case 4:
        {
            string time;
            cin.ignore();
            cout << "Enter Time: ";
            getline(cin, time);
            scheduler.searchClassByTime(time);
            break;
        }
        case 5:
            return;
        default:
            cout << "Invalid option. Try again.\n";
        }
    }
}
