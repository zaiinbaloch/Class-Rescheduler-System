#include "SchedulerManager.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

bool parseTime(const string& time, int& startHour, int& startMin, int& endHour, int& endMin) {
    try {
        size_t dash = time.find('-');
        if (dash == string::npos) return false;
        string start = time.substr(0, dash);
        string end = time.substr(dash + 1);
        size_t colon1 = start.find(':');
        size_t colon2 = end.find(':');
        if (colon1 == string::npos || colon2 == string::npos) return false;
        startHour = stoi(start.substr(0, colon1));
        startMin = stoi(start.substr(colon1 + 1));
        endHour = stoi(end.substr(0, colon2));
        endMin = stoi(end.substr(colon2 + 1));
        return (startHour >= 0 && startHour < 24 && startMin >= 0 && startMin < 60 &&
            endHour >= 0 && endHour < 24 && endMin >= 0 && endMin < 60);
    }
    catch (...) {
        return false;
    }
}

bool isTimeOverlap(const string& time1, const string& time2) {
    int start1H, start1M, end1H, end1M;
    int start2H, start2M, end2H, end2M;
    if (!parseTime(time1, start1H, start1M, end1H, end1M) ||
        !parseTime(time2, start2H, start2M, end2H, end2M)) {
        return false;
    }
    int start1 = start1H * 60 + start1M;
    int end1 = end1H * 60 + end1M;
    int start2 = start2H * 60 + start2M;
    int end2 = end2H * 60 + end2M;
    return (start1 <= end2 && start2 <= end1);
}

SchedulerManager::SchedulerManager() {
    head = NULL;
    tail = NULL;
    scheduleFile = "schedules.txt";
}

SchedulerManager::~SchedulerManager() {
    ClassScheduler* current = head;
    while (current != NULL) {
        ClassScheduler* next = current->next;
        delete current;
        current = next;
    }
}

ClassScheduler* SchedulerManager::findClassById(int id) {
    ClassScheduler* current = head;
    while (current != NULL) {
        if (current->classID == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

bool SchedulerManager::isTimeConflict(const string& time, const string& room) {
    ClassScheduler* current = head;
    while (current != NULL) {
        if (current->room == room && isTimeOverlap(current->time, time)) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void SchedulerManager::addClass(int id, const string& subj, const string& tchr,
    const int& room, const string& time, int priority) {
    if (id < 0 || priority < 0) {
        cout << "Error: Invalid ID or priority!\n";
        return;
    }
    if (findClassById(id)) {
        cout << "Error: Class ID already exists!\n";
        return;
    }
    int sh, sm, eh, em;
    if (!parseTime(time, sh, sm, eh, em)) {
        cout << "Error: Invalid time format! Use HH:MM-HH:MM\n";
        return;
    }
    if (isTimeConflict(time, to_string(room))) {
        cout << "Error: Time/Room conflict detected!\n";
        return;
    }

    ClassScheduler* newNode = new ClassScheduler(id, subj, tchr, to_string(room), time, priority);

    if (head == NULL) {
        head = tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    cout << "Class added successfully!\n";
}

void SchedulerManager::viewSchedule() {
    if (head == NULL) {
        cout << "No classes scheduled!\n";
        return;
    }

    ClassScheduler* current = head;
    cout << "\nCurrent Schedule:\n";
    while (current != NULL) {
        cout << "Class ID: " << current->classID
            << ", Subject: " << current->subject
            << ", Teacher: " << current->teacher
            << ", Room: " << current->room
            << ", Time: " << current->time
            << ", Priority: " << current->priority << endl;
        current = current->next;
    }
}

bool SchedulerManager::rescheduleClass(int id, const string& newTime, const string& newRoom) {
    ClassScheduler* cls = findClassById(id);
    if (!cls) {
        cout << "Class ID " << id << " not found!\n";
        return false;
    }
    int sh, sm, eh, em;
    if (!parseTime(newTime, sh, sm, eh, em)) {
        cout << "Error: Invalid time format! Use HH:MM-HH:MM\n";
        return false;
    }
    if (isTimeConflict(newTime, newRoom)) {
        cout << "Error: Time/Room conflict detected!\n";
        return false;
    }
    cls->time = newTime;
    cls->room = newRoom;
    cout << "Class rescheduled successfully!\n";
    return true;
}

void SchedulerManager::cancelClass(int id) {
    ClassScheduler* cls = findClassById(id);
    if (!cls) {
        cout << "Class ID " << id << " not found!\n";
        return;
    }
    if (cls->prev) {
        cls->prev->next = cls->next;
    }
    else {
        head = cls->next;
    }
    if (cls->next) {
        cls->next->prev = cls->prev;
    }
    else {
        tail = cls->prev;
    }
    delete cls;
    cout << "Class cancelled successfully!\n";
}

void SchedulerManager::searchClassById(int id) {
    ClassScheduler* cls = findClassById(id);
    if (!cls) {
        cout << "Class ID " << id << " not found!\n";
        return;
    }
    cout << "Class ID: " << cls->classID
        << ", Subject: " << cls->subject
        << ", Teacher: " << cls->teacher
        << ", Room: " << cls->room
        << ", Time: " << cls->time
        << ", Priority: " << cls->priority << endl;
}

void SchedulerManager::searchClassBySubject(const string& subj) {
    ClassScheduler* current = head;
    bool found = false;
    cout << "\nClasses with Subject: " << subj << "\n";
    while (current != NULL) {
        if (current->subject == subj) {
            cout << "Class ID: " << current->classID
                << ", Teacher: " << current->teacher
                << ", Room: " << current->room
                << ", Time: " << current->time
                << ", Priority: " << current->priority << endl;
            found = true;
        }
        current = current->next;
    }
    if (!found) {
        cout << "No classes found for subject: " << subj << endl;
    }
}

void SchedulerManager::searchClassByTeacher(const string& teacher) {
    ClassScheduler* current = head;
    bool found = false;
    cout << "\nClasses with Teacher: " << teacher << "\n";
    while (current != NULL) {
        if (current->teacher == teacher) {
            cout << "Class ID: " << current->classID
                << ", Subject: " << current->subject
                << ", Room: " << current->room
                << ", Time: " << current->time
                << ", Priority: " << current->priority << endl;
            found = true;
        }
        current = current->next;
    }
    if (!found) {
        cout << "No classes found for teacher: " << teacher << endl;
    }
}

void SchedulerManager::searchClassByTime(const string& time) {
    ClassScheduler* current = head;
    bool found = false;
    cout << "\nClasses at Time: " << time << "\n";
    while (current != NULL) {
        if (current->time == time) {
            cout << "Class ID: " << current->classID
                << ", Subject: " << current->subject
                << ", Teacher: " << current->teacher
                << ", Room: " << current->room
                << ", Priority: " << current->priority << endl;
            found = true;
        }
        current = current->next;
    }
    if (!found) {
        cout << "No classes found at time: " << time << endl;
    }
}

void SchedulerManager::swapClasses(int id1, int id2) {
    ClassScheduler* cls1 = findClassById(id1);
    ClassScheduler* cls2 = findClassById(id2);
    if (!cls1 || !cls2) {
        cout << "Error: One or both Class IDs not found!\n";
        return;
    }
    if (isTimeConflict(cls2->time, cls1->room) || isTimeConflict(cls1->time, cls2->room)) {
        cout << "Error: Swapping would cause a time/room conflict!\n";
        return;
    }
    swap(cls1->time, cls2->time);
    swap(cls1->room, cls2->room);
    cout << "Classes swapped successfully!\n";
}

void SchedulerManager::saveToFile() {
    ofstream file(scheduleFile);
    if (!file.is_open()) {
        cout << "Error: Could not save schedule file!\n";
        return;
    }
    ClassScheduler* current = head;
    while (current != NULL) {
        file << current->classID << "|" << current->subject << "|"
            << current->teacher << "|" << current->room << "|"
            << current->time << "|" << current->priority << "\n";
        current = current->next;
    }
    file.close();
    cout << "Schedule saved successfully!\n";
}

void SchedulerManager::loadFromFile() {
    ifstream file(scheduleFile);
    if (!file.is_open()) {
        cout << "Notice: Could not open schedule file.\n";
        return;
    }
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, subj, tchr, room, time, prioStr;
        if (getline(ss, idStr, '|') && getline(ss, subj, '|') &&
            getline(ss, tchr, '|') && getline(ss, room, '|') &&
            getline(ss, time, '|') && getline(ss, prioStr, '|')) {
            try {
                int id = stoi(idStr);
                int priority = stoi(prioStr);
                void addClass(int id, const string & subj, const string & tchr,
                    const string & room, const string & time, int priority);

            }
            catch (const exception& e) {
                cout << "Error parsing line: " << line << endl;
            }
        }
    }
    file.close();
}