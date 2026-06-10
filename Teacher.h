#ifndef TEACHER_H
#define TEACHER_H

#include <string>
#include "SchedulerManager.h"
#include "PriorityQueueClass.h"

class Teacher {
private:
    std::string username;
    SchedulerManager& scheduler;
    PriorityQueueClass& priorityQueue;

    // Helper function to safely get integer input
    int getIntInput(const std::string& prompt);

public:
    Teacher(const std::string& uname, SchedulerManager& sched, PriorityQueueClass& pq);

    void menu();
};

#endif // TEACHER_H
