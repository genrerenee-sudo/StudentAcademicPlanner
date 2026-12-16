#include "Student.h"
#include <stdexcept>

Student::Student(const std::string& name, const std::string& studentId)
    : name_(name), studentId_(studentId) {
    if (name_.empty() || studentId_.empty())
        throw std::invalid_argument("Student name and ID are required.");
}

const std::string& Student::name() const { return name_; }
const std::string& Student::studentId() const { return studentId_; }
const std::vector<Course>& Student::courses() const { return courses_; }

bool Student::addCourse(const Course& course) {
    if (findCourse(course.code()) != nullptr) return false;
    courses_.push_back(course);
    return true;
}

bool Student::removeCourse(const std::string& code) {
    for (auto it = courses_.begin(); it != courses_.end(); ++it) {
        if (it->code() == code) {
            courses_.erase(it);
            return true;
        }
    }
    return false;
}

Course* Student::findCourse(const std::string& code) {
    for (auto& course : courses_)
        if (course.code() == code) return &course;
    return nullptr;
}

const Course* Student::findCourse(const std::string& code) const {
    for (const auto& course : courses_)
        if (course.code() == code) return &course;
    return nullptr;
}

double Student::gpa() const {
    double weightedPoints = 0.0;
    int gradedCredits = 0;
    for (const auto& course : courses_) {
        const double points = course.gradePoints();
        if (course.completed() && points >= 0.0) {
            weightedPoints += points * course.credits();
            gradedCredits += course.credits();
        }
    }
    return gradedCredits == 0 ? 0.0 : weightedPoints / gradedCredits;
}

int Student::completedCredits() const {
    int total = 0;
    for (const auto& course : courses_)
        if (course.completed()) total += course.credits();
    return total;
}

int Student::inProgressCredits() const {
    int total = 0;
    for (const auto& course : courses_)
        if (!course.completed()) total += course.credits();
    return total;
}