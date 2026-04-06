# Architecture Overview

This prototype follows a layered, modular architecture focused on separation of concerns.

## Modules

1. **Authentication (`Auth.*`)**
   - Handles predefined credential checks.
   - Maps users to roles (`Admin`, `Teacher`, `Student`, `Parent`).
   - Student/Parent users can be linked to a student ID for profile access.

2. **Domain Model (`Student.*`)**
   - Defines `Student`, `PerformanceRecord`, and `Gender`.
   - Supports serialization/deserialization to a JSON-like delimiter format for file storage.

3. **Persistence (`FileManager.*`)**
   - File I/O for student records and parent request logs.
   - `students.dat` is line-based serialized text.
   - `requests.log` appends one request per line.

4. **Business Logic (`StudentManager.*`)**
   - CRUD operations for students.
   - Search and filtering by class/section.
   - Performance updates.

5. **Role Menus (`Roles.*`)**
   - Implements role-based CLI flows and permissions.
   - Admin: classes/sections/user visibility/settings placeholder.
   - Teacher: student and performance management.
   - Student: read-only own profile/performance.
   - Parent: read child info + submit update requests.

6. **Utilities (`Utils.*`)**
   - Input helpers, formatting, string helpers, timestamps.

7. **Entry Point (`main.cpp`)**
   - Initializes services.
   - Loads persisted data.
   - Runs shared login screen and role routing.

## Data Flow

1. User logs in through a shared prompt.
2. Auth service returns user role if credentials match.
3. Role menu calls `StudentManager` for operations.
4. `StudentManager` persists through `FileManager`.
5. Parent update requests are appended to `requests.log`.

## Extensibility Notes

- Replace flat-file storage with DB repositories (SQLite/PostgreSQL) without changing UI/menu contracts.
- Add GUI/web adapters by reusing service modules.
- Expand auth to secure hashing + session handling.
