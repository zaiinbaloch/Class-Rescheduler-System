#include "PriorityQueueClass.h"
#include <iostream>

using namespace std;

PriorityQueueClass::PriorityQueueClass() {
    front = NULL;
}

PriorityQueueClass::~PriorityQueueClass() {
    while (!isEmpty()) {
        dequeue();
    }
}

void PriorityQueueClass::enqueue(int id, const string& time, const string& room, int priority) {
    PriorityQueue* newQueue = new PriorityQueue(id, time, room, priority);

    if (front == NULL || priority > front->priority) {
        newQueue->next = front;
        front = newQueue;
    }
    else {
        PriorityQueue* temp = front;
        while (temp->next != NULL && temp->next->priority >= priority) {
            temp = temp->next;
        }
        newQueue->next = temp->next;
        temp->next = newQueue;
    }
    cout << "Request enqueued successfully!\n";
}

void PriorityQueueClass::dequeue() {
    if (front == NULL) {
        cout << "Queue is empty!\n";
        return;
    }

    PriorityQueue* temp = front;
    front = front->next;
    delete temp;
    cout << "Request dequeued successfully!\n";
}

void PriorityQueueClass::display() {
    if (front == NULL) {
        cout << "No pending requests!\n";
        return;
    }

    PriorityQueue* current = front;
    cout << "\nPending Reschedule Requests:\n";
    while (current != NULL) {
        cout << "Class ID: " << current->classID
            << ", New Time: " << current->newTime
            << ", New Room: " << current->newRoom
            << ", Priority: " << current->priority << endl;
        current = current->next;
    }
}

bool PriorityQueueClass::isEmpty() const {
    return (front == NULL);
}

void PriorityQueueClass::rescheduleProcess(SchedulerManager& manager) {
    while (!isEmpty()) {
        PriorityQueue* request = front;
        if (manager.rescheduleClass(request->classID, request->newTime, request->newRoom)) {
            dequeue();
        }
        else {
            cout << "Failed to reschedule Class ID: " << request->classID << endl;
            PriorityQueue* temp = front;
            front = front->next;
            delete temp;
        }
    }
}