#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <string>

using namespace std;

class PriorityQueue {
public:
    int classID;
    string newTime;
    string newRoom;
    int priority;
    PriorityQueue* next;

    PriorityQueue(int id, const string& time, const string& room, int p);
};

#endif