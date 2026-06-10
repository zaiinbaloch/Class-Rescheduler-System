# 🏫 Classroom Scheduling System

A comprehensive C++ classroom management system with role-based access control for administrators, teachers, and students. The system supports class scheduling, rescheduling requests with priority queuing, and automatic conflict detection — all backed by persistent file storage.

---

## 📌 Overview

The Classroom Scheduling System provides three distinct user roles, each with tailored functionality. Admins have full control over the schedule and user base. Teachers can view their timetable and submit rescheduling requests ranked by priority. Students can browse and search the schedule. All data is persisted to text files between sessions.

---

## ✨ Features

### Role-Based Access
| Role | Capabilities |
|---|---|
| **Admin** | Full class management, user management, priority queue processing |
| **Teacher** | View schedule, submit reschedule requests with priority levels |
| **Student** | View schedule, search for classes |

### Core Functionality
- **Class Management** — Add, cancel, reschedule, and swap classes
- **Conflict Detection** — Automatic time and room conflict checking before any change is applied
- **Priority Queue** — Teachers submit reschedule requests ranked by priority; admins process them in order
- **Search** — Find classes by ID, subject, teacher name, or time slot
- **Persistent Storage** — Schedule and user data saved to and loaded from text files

---

## 🗂️ Project Structure

```
├── main.cpp                  # Application entry point
│
├── User.cpp / .h             # User base class
├── UserManager.cpp / .h      # Authentication & user management
│
├── Admin.cpp / .h            # Admin role implementation
├── Teacher.cpp / .h          # Teacher role implementation
├── Student.cpp / .h          # Student role implementation
│
├── SchedulerManager.cpp / .h # Core scheduling logic
├── ClassScheduler.cpp / .h   # Class node structure (doubly linked list)
│
├── PriorityQueue.cpp / .h    # Priority queue node
├── PriorityQueueClass.cpp / .h # Priority queue manager
│
├── schedules.txt             # Persistent schedule storage
└── users.txt                 # Persistent user storage
```

---

## 💾 Data Formats

### `schedules.txt`
```
ID|Subject|Teacher|Room|Time|Priority
1|Data Structure|Muhammad Islam|102|11:00-12:00|2
```

### `users.txt`
```
username|password|role
admin|admin123|admin
teacher1|pass123|teacher
student1|pass123|student
```

---

## 🔑 Default Login Credentials

| Role    | Username | Password |
|---------|----------|----------|
| Admin   | admin    | admin123 |
| Teacher | teacher1 | pass123  |
| Student | student1 | pass123  |

> **Note:** Passwords are stored in plain text for simplicity. Do not use real credentials.

---

## ⚙️ Building & Running

### Prerequisites
- C++ compiler with C++11 support or later
- Windows OS (the project uses `windows.h` for the loading animation)

### Compile with Visual Studio
Open `Class Rescheduler.vcxproj` in Visual Studio and build the solution (`Ctrl+Shift+B`).

### Compile with MinGW / g++
```bash
g++ -std=c++11 main.cpp Admin.cpp Teacher.cpp Student.cpp User.cpp \
    UserManager.cpp SchedulerManager.cpp ClassScheduler.cpp \
    PriorityQueue.cpp PriorityQueueClass.cpp -o scheduler.exe
```

### Run
```bash
./scheduler.exe
```

---

## 🚀 Usage

### Admin
1. Log in with admin credentials
2. Add new classes with unique IDs, subjects, rooms, and time slots
3. Cancel or swap existing class time slots
4. Process teacher reschedule requests from the priority queue
5. Add new users (admin / teacher / student)

### Teacher
1. Log in with teacher credentials
2. View the current class schedule
3. Submit a reschedule request with a priority level (higher number = higher priority)
4. Search for classes by subject or time slot

### Student
1. Log in with student credentials
2. View the complete class schedule
3. Search for a specific class by ID, subject, teacher, or time

---

## 🧠 Key Algorithms & Data Structures

### Time Conflict Detection
Time strings (e.g. `11:00-12:00`) are parsed and converted to minutes since midnight. Before any class is added or rescheduled, the system checks all existing classes in the same room for overlapping intervals.

### Priority Queue
Reschedule requests submitted by teachers are inserted in priority order (higher number = higher priority). When two requests share the same priority, insertion order is preserved. The admin dequeues and processes requests from the front.

### Doubly Linked List
The schedule is stored as a doubly linked list of class nodes, enabling efficient forward and backward traversal for display, search, and modification operations.

---

## 🛠️ Technologies

- **Language:** C++11
- **Data Structures:** Doubly linked list, priority queue (custom implementations)
- **Persistence:** Plain-text file I/O (`schedules.txt`, `users.txt`)
- **Platform:** Windows (`windows.h`)
