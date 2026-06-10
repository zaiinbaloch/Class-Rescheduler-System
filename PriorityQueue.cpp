#include "PriorityQueue.h"

using namespace std;

PriorityQueue::PriorityQueue(int id, const string& time, const string& room, int p) {
    classID = id;
    newTime = time;
    newRoom = room;
    priority = p;
    next = NULL;
}