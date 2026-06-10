#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include "SchedulerManager.h"

using namespace std;

class Student {
private:
    string username;
    SchedulerManager& scheduler;

    int getIntInput(const string& prompt);  // safe integer input helper

public:
    Student(const string& uname, SchedulerManager& sched);
    void menu();
};

#endif
