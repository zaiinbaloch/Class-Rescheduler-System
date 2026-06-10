#include "Admin.h"
#include <iostream>

using namespace std;

Admin::Admin(const string& uname, SchedulerManager& sched, PriorityQueueClass& pq, UserManager& um)
    : username(uname), scheduler(sched), priorityQueue(pq), userManager(um) {
}

int Admin::getIntInput(const string& prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cout << "Invalid input. Please enter a number.\n" << prompt;
        cin.clear();
        string discard;
        getline(cin, discard);
    }
    cin.ignore();
    return value;
}void Admin::menu() {
    int choice;
    while (true) {
        cout << "\n------------------------------------"
            << "\nAdmin Menu : "
            << "\n\t1.  Add Class"
            << "\n\t2.  View Schedule"
            << "\n\t3.  Reschedule Class"
            << "\n\t4.  Cancel Class"
            << "\n\t5.  Search Class by ID"
            << "\n\t6.  Search Class by Subject"
            << "\n\t7.  Search Class by Teacher"
            << "\n\t8.  Search Class by Time"
            << "\n\t9.  Swap Classes"
            << "\n\t10. Process Priority Queue"
            << "\n\t11. Add User"
            << "\n\t12. Logout"
            << "\n------------------------------------";
            cout <<"\nEnter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            string discard;
            getline(cin, discard);
            continue;
        }
        cin.ignore(); 

        switch (choice) {
        case 1: {
            int id = getIntInput("Enter Class ID: ");
            string subj, tchr, time;
            int room;
            int priority;

            cout << "Enter Subject: "; getline(cin, subj);
            cout << "Enter Teacher: "; getline(cin, tchr);
            room = getIntInput("Enter Room: ");   
            while (!(cin >> room)) {
                cout << "Invalid input. Please enter a number.\n";
                cin.clear();
                string discard;
                getline(cin, discard);
            }
            cin.ignore();
                cout << "Enter Time (e.g., 10:00-11:00): "; getline(cin, time);
                priority = getIntInput("Enter Priority: ");

                scheduler.addClass(id, subj, tchr, room, time, priority);
                scheduler.saveToFile();
            break;
        }
        case 2:
            scheduler.viewSchedule();
            break;

        case 3: {
            int id = getIntInput("Enter Class ID: ");
            string newTime, newRoom;
            cout << "Enter New Time: "; getline(cin, newTime);
            cout << "Enter New Room: "; getline(cin, newRoom);

            if (scheduler.rescheduleClass(id, newTime, newRoom)) {
                scheduler.saveToFile();
            }
            break;
        }

        case 4: {
            int id = getIntInput("Enter Class ID: ");
            scheduler.cancelClass(id);
            scheduler.saveToFile();
            break;
        }

        case 5: {
            int id = getIntInput("Enter Class ID: ");
            scheduler.searchClassById(id);
            break;
        }

        case 6: {
            string subj;
            cout << "Enter Subject: "; getline(cin, subj);
            scheduler.searchClassBySubject(subj);
            break;
        }

        case 7: {
            string teacher;
            cout << "Enter Teacher: "; getline(cin, teacher);
            scheduler.searchClassByTeacher(teacher);
            break;
        }

        case 8: {
            string time;
            cout << "Enter Time: "; getline(cin, time);
            scheduler.searchClassByTime(time);
            break;
        }

        case 9: {
            int id1 = getIntInput("Enter First Class ID: ");
            int id2 = getIntInput("Enter Second Class ID: ");
            scheduler.swapClasses(id1, id2);
            scheduler.saveToFile();
            break;
        }

        case 10:
            priorityQueue.rescheduleProcess(scheduler);
            scheduler.saveToFile();
            break;

        case 11: {
            string uname, pass, role;
            cout << "Enter Username: "; getline(cin, uname);
            cout << "Enter Password: "; getline(cin, pass);
            cout << "Enter Role (admin/teacher/student): "; getline(cin, role);

            if (userManager.addUser(uname, pass, role)) {
                cout << "User added successfully!\n";
            }
            else {
                cout << "Error: Username already exists or invalid role!\n";
            }
            break;
        }

        case 12:
            cout << "Logging out...\n";
            return;

        default:
            cout << "Invalid option. Try again.\n";
        }
    }
}