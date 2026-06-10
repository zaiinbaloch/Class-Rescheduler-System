#include "ClassScheduler.h"

using namespace std;

ClassScheduler::ClassScheduler(int id, const string& subj, const string& tchr,
    const string& rm, const string& t, int prio) {
    classID = id;
    subject = subj;
    teacher = tchr;
    room = rm;
    time = t;
    priority = prio;
    next = NULL;
    prev = NULL;
}