#ifndef CLASS_SCHEDULER_H
#define CLASS_SCHEDULER_H

#include <string>

using namespace std;

class ClassScheduler {
public:
    int classID;
    string subject;
    string teacher;
    string room;
    string time; // Format: "HH:MM-HH:MM"
    int priority;
    ClassScheduler* next;
    ClassScheduler* prev;

    ClassScheduler(int id, const string& subj, const string& tchr,
        const string& rm, const string& t, int prio);
};

#endif