# Student Management System (C++23)

A console-based **Student Management System** prototype for a full school setup:
**Nursery, LKG, UKG, and Classes 1–12**.

This project is designed as a mini School ERP simulation with **role-based access** for:
- Admin
- Teacher
- Student
- Parent

It emphasizes modular architecture, beginner-friendly code, and production-style repository organization.

---

## Features

- Shared login screen for all roles.
- Dummy authentication with predefined credentials.
- Role-based access control and separate menu workflows.
- Student CRUD operations (add/view/search/update/delete).
- Student profile includes identity, contact, admission, and performance data.
- Performance tracking with marks and remarks.
- File-based persistence using only standard C++.
- Parent request logging to a dedicated log file.

---

## Role-Based System

### Admin
- Create classes (Nursery–12)
- Create sections (A/B/C)
- View all users
- System settings placeholder

### Teacher
- Add student records
- Update student details
- Delete students
- View students by class/section
- Search students by name
- Add academic performance

### Student
- View own profile
- View own performance
- Read-only access

### Parent
- View child profile
- View child performance
- Send request to update details (logged in `data/requests.log`)

---

## Student Data Model

Each student record contains:
- Auto-generated Student ID
- Full name
- Class (Nursery–12)
- Section
- DOB
- Gender
- Address
- Parent name
- Phone number
- Admission date
- Performance data (subject, marks, remarks)

---

## Repository Structure

```text
student-management-system/
│
├── src/
│   ├── main.cpp
│   ├── Auth.cpp
│   ├── Student.cpp
│   ├── StudentManager.cpp
│   ├── FileManager.cpp
│   ├── Roles.cpp
│   └── Utils.cpp
│
├── include/
│   ├── Auth.hpp
│   ├── Student.hpp
│   ├── StudentManager.hpp
│   ├── FileManager.hpp
│   ├── Roles.hpp
│   └── Utils.hpp
│
├── data/
│   ├── students.dat
│   └── requests.log
│
├── docs/
│   └── architecture.md
│
├── Makefile
├── .gitignore
├── LICENSE
└── README.md
```

---

## Build Instructions

### Prerequisites
- `g++` with C++23 support, or
- `clang++` with C++23 support

### Build with Make

```bash
make build
```

### Run

```bash
make run
```

### Clean

```bash
make clean
```

### Build manually (G++)

```bash
g++ -std=c++23 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp -o sms_app
```

### Build manually (Clang++)

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp -o sms_app
```

---

## Demo Credentials

- **Admin**: `admin / admin123`
- **Teacher**: `teacher / teach123`
- **Student**: `student / stud123`
- **Parent**: `parent / parent123`

> Student and Parent demo users are linked to Student ID `1` in seeded data.

---

## Persistence

- `data/students.dat` stores serialized student records.
- `data/requests.log` stores parent update requests with timestamps.

No external library is used; persistence is implemented with `<fstream>`.

---

## Screenshots

> Placeholder: Add terminal screenshots or UI snapshots here in future revisions.

---

## Future Roadmap

- GUI desktop client (Qt / ImGui)
- Database-backed storage (SQLite / PostgreSQL)
- Web version (Spring Boot or Node.js backend + frontend)
- Better authentication (hashed passwords, sessions, permission policies)
- Reporting and analytics module

---

## License

This project is licensed under the MIT License.
