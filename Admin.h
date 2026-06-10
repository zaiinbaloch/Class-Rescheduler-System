#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include "SchedulerManager.h"
#include "PriorityQueueClass.h"
#include "UserManager.h"

using namespace std;

class Admin {
private:
    string username;
    SchedulerManager& scheduler;
    PriorityQueueClass& priorityQueue;
    UserManager& userManager;

    int getIntInput(const string& prompt);  // <-- Make sure this is here!

public:
    Admin(const string& uname, SchedulerManager& sched, PriorityQueueClass& pq, UserManager& um);
    void menu();
};

#endif
