#ifndef PRIORITY_QUEUE_CLASS_H
#define PRIORITY_QUEUE_CLASS_H

#include "PriorityQueue.h"
#include "SchedulerManager.h"

using namespace std;

class PriorityQueueClass {
private:
    PriorityQueue* front;

public:
    PriorityQueueClass();
    ~PriorityQueueClass();

    void enqueue(int id, const string& time, const string& room, int priority);
    void dequeue();
    void display();
    bool isEmpty() const;
    void rescheduleProcess(SchedulerManager& manager);
};

#endif