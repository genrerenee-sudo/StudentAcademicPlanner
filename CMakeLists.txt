cmake_minimum_required(VERSION 3.16)
project(StudentAcademicPlanner VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(student_planner
    src/main.cpp
    src/Course.cpp
    src/Student.cpp
    src/Storage.cpp
    src/AcademicPlanner.cpp
)

target_include_directories(student_planner PRIVATE include)