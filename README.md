# Student Academic Planner

A C++17 application designed to help college students organize their academic progress, manage coursework, and monitor degree completion.

## Overview

Student Academic Planner is a command-line application that provides students with tools to manage their academic records. The application supports course management, weighted GPA calculations, credit tracking, and persistent data storage.

## Features

- **Course Management:** Add, edit, view, and delete courses.
- **GPA Calculation:** Calculate cumulative GPA using a weighted 4.0 grading scale.
- **Credit Tracking:** Monitor completed and in-progress credit hours.
- **Degree Progress:** Estimate progress toward a 120-credit degree.
- **Data Persistence:** Save and retrieve course records using CSV files.
- **Input Validation:** Validate course information, grades, and credit hours.

## Technologies

- C++17
- Object-Oriented Programming
- Standard Template Library (STL)
- File I/O
- CSV Data Storage
- CMake
- Git and GitHub

## Project Structure

```text
StudentAcademicPlanner/
├── include/
│   ├── AcademicPlanner.h
│   ├── Course.h
│   ├── Storage.h
│   └── Student.h
├── src/
│   ├── AcademicPlanner.cpp
│   ├── Course.cpp
│   ├── Storage.cpp
│   ├── Student.cpp
│   └── main.cpp
├── data/
├── tests/
├── CMakeLists.txt
├── README.md
└── .gitignore
```

## Installation and Execution

### Requirements
- C++17 compatible compiler
- Git
- VS Code (recommended)

### Compile

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/Course.cpp src/Student.cpp src/Storage.cpp src/AcademicPlanner.cpp -o student_planner.exe
```

### Run

```bash
./student_planner.exe
```

## GPA Calculation

The application uses a weighted GPA formula:

GPA = Total Quality Points / Total Graded Credit Hours

| Grade | Grade Points |
|---|---:|
| A | 4.0 |
| B | 3.0 |
| C | 2.0 |
| D | 1.0 |
| F | 0.0 |

In-progress courses are excluded from GPA calculations.

## Future Improvements

- SQLite database integration
- Automated unit testing
- Course prerequisite validation
- Semester scheduling and conflict detection
- Graphical user interface

## Author

Developed as a software engineering portfolio project to demonstrate C++ programming, object-oriented design, data management, and application development.
