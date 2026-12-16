#include "AcademicPlanner.h"
#include "Student.h"
#include <iostream>
#include <string>

int main() {
    std::cout << "Welcome to Student Academic Planner!\n";
    std::string name;
    std::string id;

    std::cout << "Enter student name: ";
    std::getline(std::cin, name);
    std::cout << "Enter a student ID (any identifier you choose): ";
    std::getline(std::cin, id);

    try {
        Student student(name, id);
        AcademicPlanner::run(student);
    } catch (const std::exception& e) {
        std::cerr << "Application error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}