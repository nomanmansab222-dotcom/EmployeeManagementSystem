# Employee Management System

A modern desktop **Employee Management System** built with **C++**, **Qt Widgets**, and **Qt Charts**. The application provides an intuitive interface for managing employee records, generating reports, searching, sorting, and exporting data.

> This project demonstrates Object-Oriented Programming (OOP), the Qt Model/View architecture, and clean software design principles.

---

## Preview

> Add screenshots here after uploading them.

| Dashboard | Add Employee | Reports |
|-----------|--------------|---------|
| ![Dashboard](screenshots/dashboard.png) | ![Add Employee](screenshots/add_employee.png) | ![Reports](screenshots/reports.png) |

---

# Features

### Employee Management
- Add new employees
- Edit employee information
- Delete employee records
- View complete employee details
- Automatic Employee ID handling

### Search & Filtering
- Real-time search
- Case-insensitive filtering
- Fast employee lookup

### Sorting
- Sort by different employee attributes
- Uses **QSortFilterProxyModel**
- Efficient table management

### Reports
- Employee statistics
- Charts using Qt Charts
- Visual summaries

### Data Management
- Save employee data
- Export data to CSV
- Persistent storage

### User Interface
- Modern Qt Widgets interface
- Menu Bar
- Tool Bar
- Status Bar
- Responsive layouts
- Professional styling

---

# Technologies Used

| Technology | Purpose |
|------------|---------|
| C++17 | Core Programming Language |
| Qt 6 Widgets | Desktop GUI |
| Qt Charts | Graphs & Reports |
| Model/View Architecture | Data Management |
| QAbstractTableModel | Custom Data Model |
| QSortFilterProxyModel | Sorting & Filtering |
| CMake | Build System |

---

# Project Architecture

```
EmployeeManagementSystem
│
├── include/
│   ├── DashboardWindow
│   ├── Employee
│   ├── EmployeeRepository
│   ├── EmployeeFactory
│   ├── EmployeeTableModel
│   ├── ReportsWidget
│   ├── SearchFilterWidget
│   ├── AddEmployeeDialog
│   ├── EmployeeDetailDialog
│   ├── StyleManager
│   └── Utilities
│
├── src/
│
├── main.cpp
│
└── CMakeLists.txt
```

---

# Object-Oriented Concepts Used

- Encapsulation
- Abstraction
- Inheritance
- Polymorphism
- Factory Design Pattern
- Interface-based Design
- Separation of Concerns

---

# Qt Concepts Used

- Qt Widgets
- Signals & Slots
- Model/View Architecture
- QAbstractTableModel
- QSortFilterProxyModel
- QMainWindow
- Dialogs
- Layout Management
- Qt Charts

---

# Application Workflow

```
Start Application
        │
        ▼
Load Employee Data
        │
        ▼
Display Dashboard
        │
        ├──────────────┐
        │              │
        ▼              ▼
 Add/Edit/Delete    Search/Sort
        │              │
        └──────┬───────┘
               ▼
        Update Table
               │
               ▼
     Save / Export Data
```

---

# Installation

## Clone Repository

```bash
git clone https://github.com/yourusername/EmployeeManagementSystem.git
```

---

## Build

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

---

## Requirements

- Qt 6.x (or Qt 5.15+)
- C++17 Compiler
- CMake 3.16+

---

# Screenshots

## Dashboard

(Add screenshot)

---

## Employee Details

(Add screenshot)

---

## Reports

(Add screenshot)

---

# Skills Demonstrated

- Desktop Application Development
- C++ Programming
- Qt Framework
- OOP
- Model/View Architecture
- Data Structures
- Software Design
- GUI Design
- Clean Code
- CMake

---

# Future Improvements

- SQLite database integration
- Authentication/Login System
- Dark & Light themes
- PDF report generation
- Undo/Redo
- Role-based access control
- Advanced analytics
- REST API integration

---

# Learning Outcomes

Through this project I gained practical experience in:

- Building professional desktop applications
- Designing scalable C++ software
- Implementing the Qt Model/View framework
- Creating reusable components
- Managing large GUI projects
- Applying object-oriented design principles

---

# Author

**Noman Mansab**

- GitHub: https://github.com/nomanmansab222-dotcom
- LinkedIn: https://www.linkedin.com/in/noman-mansab-444968376/

---

# License

This project is released under the MIT License.

---

## If you found this project useful, consider giving it a ⭐ on GitHub.