# Student Academic Planner

A command-line academic planning application written in C++17. It lets a student manage courses, calculate a weighted GPA, track completed and in-progress credits, and persist records between sessions.

## Features

- Add, view, edit, and delete courses (CRUD).
- Validate course credits and letter grades.
- Calculate a weighted GPA using completed, graded courses.
- Exclude in-progress courses from GPA calculations.
- Track completed and in-progress credits.
- Estimate progress toward a sample 120-credit degree.
- Save and load records using a CSV file.
- Organize the application into separate classes and source/header files.

## Tech stack

- C++17
- Standard Template Library (`std::vector`, strings, streams)
- CSV-based file persistence
- CMake build configuration

## Build with g++ (Windows / MSYS2)

Open a terminal in the project root:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/Course.cpp src/Student.cpp src/Storage.cpp src/AcademicPlanner.cpp -o student_planner.exe
```

Run:

```bash
./student_planner.exe
```

The program creates/uses `data/student_courses.csv` relative to the project root. Run it from the project root so the data path resolves correctly.

## Build with CMake

```bash
cmake -S . -B build
cmake --build build
```

Run the executable produced in the `build` directory (the exact path depends on your generator).

## GPA calculation

The application uses a standard 4.0 scale: A=4, B=3, C=2, D=1, F=0. GPA is weighted by course credits:

`GPA = sum(grade points × course credits) / sum(graded completed course credits)`

Courses marked `IP` (in progress) are not included.

## Notes and limitations

- The 120-credit degree target is a configurable example, not an official degree audit.
- The CSV format is intentionally simple; commas in entered fields are replaced with spaces.
- This is a learning/portfolio project, not an official university advising system.
- Runtime student data is excluded from Git by `.gitignore` to avoid publishing personal information.

## Planned improvements

- SQLite database integration.
- Unit tests and automated test execution.
- Prerequisite rules and semester schedule conflict detection.
- Search and sorting features.
- Graphical interface or REST API.
