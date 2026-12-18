# COMSATS Student Portal — C++ OOP Project (with File Handling)

A semester project built around core Object-Oriented Programming concepts in C++. The system models a university portal with three roles — **Admin**, **Teacher**, and **Student** — and persists every piece of data (users, courses, enrollments, assignments, submissions, marks, attendance, and results) to plain text files, so nothing is lost between runs.

Two front ends are included:

- **Console application** (`main.cpp`) — the original entry point.
- **Qt Widgets GUI** (`qt_main.cpp`) — a desktop interface built on the same OOP classes and the same `data/*.txt` persistence format.

The two entry points are intentionally kept separate to avoid duplicate `main()` definitions; the Qt build excludes `main.cpp`.

---

## Table of Contents

- [Features at a Glance](#features-at-a-glance)
- [Getting Started](#getting-started)
  - [Console Build (Makefile / g++)](#console-build-makefile--g)
  - [Qt Widgets GUI Build](#qt-widgets-gui-build)
  - [Windows Build (MSYS2 UCRT64 / MinGW)](#windows-build-msys2-ucrt64--mingw)
- [Default Login](#default-login)
- [Roles & Permissions](#roles--permissions)
- [Grading & Assessment Model](#grading--assessment-model)
- [Notifications](#notifications)
- [Data Files](#data-files)
- [Project Structure](#project-structure)
- [Screenshots](#screenshots)

---

## Features at a Glance

- OOP hierarchy: `User`, `Admin`, `Teacher`, `Student`, `Course`, `ResultCard`
- Runtime polymorphism through virtual profile display; overloaded role-aware login; private role-specific profile attributes
- All data persisted via `fstream` to a `data/` folder — survives restarts
- Role-based dashboards for Admin, Teacher, and Student
- Assignment creation, submission, and status tracking, including file attachments
- Configurable per-course assessment weighting (lab vs. non-lab courses)
- Automatic letter-grade computation
- Built-in, persistent notification system with unread badges
- Editable contact profiles (email & phone) for every role
- Student academic profile: registration number, department, program, batch, section and semester
- Teacher professional profile: employee ID, department, specialization, designation and qualification

---

## Getting Started

### Console Build (Makefile / g++)

**Option 1 — Makefile** (Linux/macOS, or Windows with MinGW + `make`)

```bash
make
./StudentPortal      # Linux/macOS
StudentPortal.exe    # Windows
```

**Option 2 — compile directly with g++**

```bash
g++ -std=c++11 -Wall main.cpp User.cpp Admin.cpp Teacher.cpp Student.cpp Course.cpp ResultCard.cpp -o StudentPortal
./StudentPortal
```

On first run, the program automatically creates a `data/` folder with empty `.txt` data files and seeds a default admin account (see [Default Login](#default-login)).

### Qt Widgets GUI Build

The Qt front end (`qt_main.cpp`) uses standard Qt widgets only (no custom widgets) and reuses the same OOP classes and `data/*.txt` format as the console app.

**With qmake (Qt 5 or Qt 6)**

Open a Qt-enabled terminal in the project folder and run:

```bash
qmake StudentPortalQt.pro
make
```

Then run `StudentPortalQt.exe` (Windows) or `./StudentPortalQt` (Linux/macOS).

**With CMake**

```bash
cmake -S . -B build
cmake --build build --config Release
```

On first launch, the GUI creates the same `data/` files and default admin account if the user file is empty.

### Windows Build (MSYS2 UCRT64 / MinGW)

From the project folder, in a VS Code PowerShell terminal:

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/msys64/ucrt64"
cmake --build build --parallel
.\build\StudentPortalQt.exe
```

---

## Default Login

| Field    | Value      |
| -------- | ---------- |
| Username | `admin`    |
| Password | `admin123` |

Log in as admin to create courses and student/teacher accounts, or use **Register** on the main menu / login screen for students and teachers to self-sign-up.

---

## Roles & Permissions

### Admin

- Add student accounts; manage and reset logins
- Create courses and mark them as lab or non-lab
- Assign teachers to courses
- Enroll students in courses

### Teacher

- Create assignments (title, description, due date, optional attachment)
- Review and approve student submissions
- Upload assessment marks
- Mark attendance
- Generate course results (letter grade auto-computed)

### Student

- View enrolled courses
- View and submit assignments; open attachments
- Check submission status
- View marks, attendance, and results

All three roles can edit their own **email** and **phone number** from **My Profile**. Username, role, and name are not editable there.

---

## Grading & Assessment Model

**Letter grade scale:**

| Grade | Minimum  |
| ----- | -------- |
| A+    | ≥ 90     |
| A     | ≥ 85     |
| A-    | ≥ 80     |
| B+    | ≥ 75     |
| B     | ≥ 70     |
| B-    | ≥ 65     |
| C     | ≥ 60     |
| D     | ≥ 50     |
| F     | below 50 |

**Non-lab courses** (total 100):

| Component   | Weight |
| ----------- | ------ |
| Quizzes     | 15     |
| Assignments | 10     |
| Midterm     | 25     |
| Final       | 50     |

**Lab courses** — theory components scaled to 75, plus practical components (overall 100):

| Component   | Weight |
| ----------- | ------ |
| Quiz        | 11.25  |
| Assignment  | 7.50   |
| Midterm     | 18.75  |
| Final       | 37.50  |
| Practical   | 10     |
| Viva        | 5      |
| Lab Reports | 10     |

Notes on scoring:

- A course can have up to 4 quizzes and 4 assignments; each type contributes equally to its overall weight (e.g., the 4 quizzes together make up the 15 marks for a non-lab course).
- Each quiz/assignment may have its own maximum (e.g., 5 or 10 marks) and is normalized against that maximum before being combined.
- An assessment that hasn't been uploaded yet contributes zero until entered.
- Teachers select the assessment by **Quiz No. 1–4** or **Assignment No. 1–4**; re-entering the same numbered assessment updates the existing record rather than creating a duplicate.
- Each assessment is stored separately with its type, number, obtained marks, maximum marks, teacher, and timestamp. Older total-mark records remain readable for backward compatibility.

---

## Notifications

- Persistent notifications are stored in `data/notifications.txt` (created automatically on first launch), with read/unread history.
- Triggers:
  - Assignment creation → notifies enrolled students
  - Solution upload → notifies the assigned teacher
  - Assessment mark upload/update → notifies the relevant student
  - Due-date reminder → one-time reminder to teachers and enrolled students when an assignment is due the next day, shown at login
- A red unread-count badge appears beside **Notifications**; opening the notification history marks items as read and refreshes the badge.

---

## Data Files

All persistent data lives under `data/`, using pipe-delimited (`|`) text files:

| File                     | Format                                                                                                                                       |
| ------------------------ | -------------------------------------------------------------------------------------------------------------------------------------------- |
| `data/users.txt`         | Common fields: `username\|password\|role\|name\|email\|phone`; student records append `registrationNo\|department\|program\|batch\|section\|semester`; teacher records append `employeeID\|department\|specialization\|designation\|qualification`                                                                                               |
| `data/courses.txt`       | `courseID\|courseName\|creditHours\|teacherUsername\|hasLab`                                                                                 |
| `data/enrollments.txt`   | `studentUsername\|courseID`                                                                                                                  |
| `data/assignments.txt`   | `assignmentID\|courseID\|title\|description\|dueDate` (an optional 6th field stores an attachment path; records without it remain supported) |
| `data/submissions.txt`   | `assignmentID\|studentUsername\|solution\|status`                                                                                            |
| `data/marks.txt`         | `student\|courseID\|type\|number\|obtained\|maximum\|teacher\|timestamp` (current format; legacy total-mark formats remain readable)         |
| `data/attendance.txt`    | `studentUsername\|courseID\|date\|status`                                                                                                    |
| `data/results.txt`       | `resultID\|studentUsername\|courseName\|marks\|grade\|semester`                                                                              |
| `data/notifications.txt` | Notification history (read/unread status) — created automatically                                                                            |
| `data/assignment_files/` | Copies of assignment attachments, referenced by relative path from `assignments.txt`                                                         |

**Submission status handling:**

- A submitted solution is saved with status `Submitted` immediately and appears in the teacher's _Submitted Solutions_ list — it is never counted as missing.
- The teacher's _Pending Assignments_ view lists only enrolled students who have **not yet** submitted a solution for a given assignment.
- Older records that used the legacy `Pending` label are treated as submitted when displayed, since a submission record already exists for them.

---

## Project Structure

```
.
├── main.cpp                 # Console entry point (excluded from Qt build)
├── qt_main.cpp              # Qt Widgets GUI entry point
├── User.cpp / .h
├── Admin.cpp / .h
├── Teacher.cpp / .h
├── Student.cpp / .h
├── Course.cpp / .h
├── ResultCard.cpp / .h
├── StudentPortalQt.pro      # qmake project file
├── CMakeLists.txt           # CMake build file
├── Makefile                 # Console build
└── data/                    # Created automatically on first run
    ├── users.txt
    ├── courses.txt
    ├── enrollments.txt
    ├── assignments.txt
    ├── submissions.txt
    ├── marks.txt
    ├── attendance.txt
    ├── results.txt
    ├── notifications.txt
    └── assignment_files/
```

---

## Screenshots

The Qt GUI includes dedicated dashboards for each role.

### Sign In

COMSATS-branded login screen with username/password fields and a "Show" password toggle.

![Sign In](/sign-in.png)

### Admin Dashboard

Overview of total students, teachers, and courses, plus quick actions for adding students and managing teachers/courses.

![Admin Dashboard](/admin-dashboard.png)

### Student Dashboard

Snapshot of enrolled courses, pending assignments, and submissions, with quick links to courses, marks, attendance, and the result card.

![Student Dashboard](/student-dashboard.png)

### Teacher Dashboard

Overview of assigned courses, pending submissions, and created assignments, with quick actions for assignments, marks, attendance, and results.

![Teacher Dashboard](/teacher-dashboard.png)

---

## License

Add your preferred license here (e.g., MIT) if this project will be shared or submitted publicly.
