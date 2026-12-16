#include "Storage.h"
#include <fstream>
#include <sstream>

namespace {
std::string cleanField(std::string value) {
    for (char& ch : value) if (ch == ',' || ch == '\n' || ch == '\r') ch = ' ';
    return value;
}
}

bool Storage::save(const Student& student, const std::string& filename) {
    std::ofstream out(filename);
    if (!out) return false;

    out << "STUDENT," << cleanField(student.name()) << ',' << cleanField(student.studentId()) << '\n';
    out << "COURSE,code,title,credits,grade,semester,completed\n";
    for (const auto& c : student.courses()) {
        out << "COURSE," << cleanField(c.code()) << ',' << cleanField(c.title()) << ','
            << c.credits() << ',' << c.grade() << ',' << cleanField(c.semester()) << ','
            << (c.completed() ? 1 : 0) << '\n';
    }
    return static_cast<bool>(out);
}

bool Storage::load(Student& student, const std::string& filename) {
    std::ifstream in(filename);
    if (!in) return false;

    std::string line;
    bool foundStudent = false;
    std::vector<Course> loadedCourses;

    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string type;
        std::getline(ss, type, ',');
        if (type == "STUDENT") {
            std::string name, id;
            std::getline(ss, name, ',');
            std::getline(ss, id, ',');
            if (name != student.name() || id != student.studentId()) return false;
            foundStudent = true;
        } else if (type == "COURSE") {
            std::string code, title, creditsText, grade, semester, completedText;
            std::getline(ss, code, ',');
            if (code == "code") continue; // Header row.
            std::getline(ss, title, ',');
            std::getline(ss, creditsText, ',');
            std::getline(ss, grade, ',');
            std::getline(ss, semester, ',');
            std::getline(ss, completedText, ',');
            try {
                int credits = std::stoi(creditsText);
                bool completed = completedText == "1";
                loadedCourses.emplace_back(code, title, credits, grade, semester, completed);
            } catch (...) {
                return false;
            }
        }
    }

    if (!foundStudent) return false;
    for (const auto& course : loadedCourses) {
        if (!student.addCourse(course)) return false;
    }
    return true;
}