# FitLife Wellness Management System (C-CLI)

FitLife is a robust, console-based Health & Wellness Tracking System built entirely in C. The application leverages core computer science concepts such as **Data Structures** (Linked Lists, Stacks, Queues) and **Memory Management** to provide a comprehensive fitness tracking experience without relying on external databases.

## 🚀 Features

* **Role-Based Access Control (RBAC):** Distinct administrative and user workflows. Admins have elevated privileges to view system logs and manage users.
* **Persistent Flat-File Storage:** Utilizes C's File I/O (`<stdio.h>`) to reliably store user profiles, credentials, and workout histories locally.
* **Workout Management (Queues):** Workouts are processed and displayed chronologically using a Queue (FIFO) data structure.
* **Goal Tracking (Stacks):** Personal fitness goals are tracked using a Stack (LIFO) structure, keeping the latest targets top-of-mind.
* **Algorithmic Analytics:** Dynamically calculates Calories Per Minute (CPM) and total calories burned based on exercise duration, pace, and user body weight.
* **System Event Logging:** Automatically tracks admin logins and user events in a dedicated system log file using timestamps (`<time.h>`).

## 🛠️ Technical Architecture
* **Language:** C
* **Data Structures:** Singly Linked Lists, Stacks, Queues
* **File Management:** Standard C File I/O for data persistence and audit logging
* **Time Utilities:** `time.h` for report filtering and timestamping

## ⚙️ How to Compile & Run

### Prerequisites
Make sure you have a C compiler installed (like `GCC` via MinGW on Windows, or standard GCC on Linux/Mac).

### Compilation
Open your terminal and run the following command to compile the project:
```bash
gcc main.c goal.c report.c user.c workout.c -o health_tracker
```

### Execution
Run the compiled executable:
* **Windows:** `.\health_tracker.exe`
* **Linux/Mac:** `./health_tracker`

## 👥 User Roles & Demo Accounts
* **Admin Login:**
  * **Username:** `admin`
  * **Password:** `fitlife123`
* **Standard User:** You can register a new account via the main menu.

## 📁 Project Structure
* `main.c`: Core application loop and user/admin dashboard logic.
* `user.c / user.h`: User authentication, registration, and linked list management.
* `workout.c / workout.h`: Workout tracking implementation using Queues.
* `goal.c / goal.h`: Goal setting and progress tracking using Stacks.
* `report.c / report.h`: Generates weekly/monthly analytics based on date ranges.

## 👨‍💻 Author
**Krishna** 
*(Link your LinkedIn / Portfolio here)*
