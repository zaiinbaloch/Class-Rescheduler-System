#ifndef SCHEDULER_MANAGER_H
#define SCHEDULER_MANAGER_H

#include "ClassScheduler.h"
#include <string>

using namespace std;

class SchedulerManager {
private:
    ClassScheduler* head;
    ClassScheduler* tail;
    string scheduleFile;

    ClassScheduler* findClassById(int id);
    bool isTimeConflict(const string& time, const string& room);

public:
    SchedulerManager();
    ~SchedulerManager();

    void addClass(int id, const string& subj, const string& tchr,
        const int& room, const string& time, int priority);
    void viewSchedule();
    bool rescheduleClass(int id, const string& newTime, const string& newRoom);
    void cancelClass(int id);
    void searchClassById(int id);
    void searchClassBySubject(const string& subj);
    void searchClassByTeacher(const string& teacher);
    void searchClassByTime(const string& time);
    void swapClasses(int id1, int id2);
    void saveToFile();
    void loadFromFile();
};

#endif