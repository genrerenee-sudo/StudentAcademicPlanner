#include "AcademicPlanner.h"
#include "Storage.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

namespace {
const std::string DATA_FILE = "data/student_courses.csv";

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int readInt(const std::string& prompt, int min, int max) {
    while (true) {
        std::cout << prompt;
        int value;
        if (std::cin >> value && value >= min && value <= max) {
            clearInput();
            return value;
        }
        std::cout << "Enter a number from " << min << " to " << max << ".\n";
        clearInput();
    }
}

bool readYesNo(const std::string& prompt) {
    while (true) {
        std::string answer = readLine(prompt + " (y/n): ");
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;
        std::cout << "Please enter y or n.\n";
    }
}

void listCourses(const Student& student) {
    if (student.courses().empty()) {
        std::cout << "\nNo courses have been added yet.\n";
        return;
    }
    std::cout << "\n" << std::left << std::setw(12) << "CODE"
              << std::setw(28) << "COURSE" << std::setw(9) << "CREDITS"
              << std::setw(9) << "GRADE" << std::setw(16) << "SEMESTER"
              << "STATUS\n";
    std::cout << std::string(85, '-') << '\n';
    for (const auto& c : student.courses()) {
        std::cout << std::left << std::setw(12) << c.code()
                  << std::setw(28) << c.title().substr(0, 26)
                  << std::setw(9) << c.credits()
                  << std::setw(9) << c.grade()
                  << std::setw(16) << c.semester()
                  << (c.completed() ? "Completed" : "In progress") << '\n';
    }
}

void addCourse(Student& student) {
    std::cout << "\n--- Add a course ---\n";
    std::string code = readLine("Course code (example COP-3330): ");
    std::string title = readLine("Course title: ");
    int credits = readInt("Credits (1-6): ", 1, 6);
    std::string grade;
    while (true) {
        grade = readLine("Grade (A, B, C, D, F, or IP): ");
        if (Course::isValidGrade(grade)) break;
        std::cout << "Invalid grade. Use uppercase A, B, C, D, F, or IP.\n";
    }
    std::string semester = readLine("Semester (example Spring 2027): ");
    bool completed = readYesNo("Has the course been completed?");
    try {
        Course course(code, title, credits, grade, semester, completed);
        if (student.addCourse(course))
            std::cout << "Course added successfully.\n";
        else
            std::cout << "A course with that code already exists.\n";
    } catch (const std::exception& e) {
        std::cout << "Could not add course: " << e.what() << '\n';
    }
}

void editCourse(Student& student) {
    std::string code = readLine("\nEnter the course code to edit: ");
    Course* course = student.findCourse(code);
    if (!course) {
        std::cout << "Course not found.\n";
        return;
    }
    std::string title = readLine("New title: ");
    int credits = readInt("New credits (1-6): ", 1, 6);
    std::string grade;
    while (true) {
        grade = readLine("New grade (A, B, C, D, F, or IP): ");
        if (Course::isValidGrade(grade)) break;
        std::cout << "Invalid grade.\n";
    }
    std::string semester = readLine("New semester: ");
    bool completed = readYesNo("Has the course been completed?");
    try {
        course->update(title, credits, grade, semester, completed);
        std::cout << "Course updated.\n";
    } catch (const std::exception& e) {
        std::cout << "Could not update course: " << e.what() << '\n';
    }
}

void showProgress(const Student& student) {
    constexpr int degreeCredits = 120;
    int completed = student.completedCredits();
    int remaining = completed >= degreeCredits ? 0 : degreeCredits - completed;
    std::cout << "\n--- Academic overview ---\n";
    std::cout << "Student: " << student.name() << " (" << student.studentId() << ")\n";
    std::cout << std::fixed << std::setprecision(2) << "GPA: " << student.gpa() << '\n';
    std::cout << "Completed credits: " << completed << " / " << degreeCredits << '\n';
    std::cout << "In-progress credits: " << student.inProgressCredits() << '\n';
    std::cout << "Estimated credits remaining: " << remaining << '\n';
    double percent = (completed * 100.0) / degreeCredits;
    std::cout << "Degree progress: " << std::setprecision(1) << percent << "%\n";
    std::cout << "(Progress uses a sample 120-credit degree requirement; adjust for your program.)\n";
}

void deleteCourse(Student& student) {
    std::string code = readLine("\nEnter the course code to delete: ");
    std::cout << (student.removeCourse(code) ? "Course deleted.\n" : "Course not found.\n");
}
}

void AcademicPlanner::run(Student& student) {
    Storage::load(student, DATA_FILE);
    while (true) {
        std::cout << "\n====================================\n";
        std::cout << "       STUDENT ACADEMIC PLANNER\n";
        std::cout << "====================================\n";
        std::cout << "1. Add course\n2. View courses\n3. Edit course\n4. Delete course\n";
        std::cout << "5. View GPA and degree progress\n6. Save data\n7. Exit\n";
        int choice = readInt("Choose an option (1-7): ", 1, 7);

        switch (choice) {
            case 1: addCourse(student); break;
            case 2: listCourses(student); break;
            case 3: editCourse(student); break;
            case 4: deleteCourse(student); break;
            case 5: showProgress(student); break;
            case 6:
                std::cout << (Storage::save(student, DATA_FILE)
                    ? "Data saved to " + DATA_FILE + "\n"
                    : "Could not save data. Check that the data folder exists.\n");
                break;
            case 7:
                if (Storage::save(student, DATA_FILE))
                    std::cout << "Data saved. Goodbye!\n";
                else
                    std::cout << "Warning: data could not be saved.\n";
                return;
        }
    }
}