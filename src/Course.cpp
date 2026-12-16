#include "Course.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>

Course::Course(const std::string& code, const std::string& title, int credits,
               const std::string& grade, const std::string& semester, bool completed)
    : code_(code), title_(title), credits_(credits), grade_(grade),
      semester_(semester), completed_(completed) {
    if (code_.empty() || title_.empty()) throw std::invalid_argument("Course code and title are required.");
    if (credits_ < 1 || credits_ > 6) throw std::invalid_argument("Credits must be between 1 and 6.");
    if (!isValidGrade(grade_)) throw std::invalid_argument("Grade must be A, B, C, D, F, or IP.");
}

const std::string& Course::code() const { return code_; }
const std::string& Course::title() const { return title_; }
int Course::credits() const { return credits_; }
const std::string& Course::grade() const { return grade_; }
const std::string& Course::semester() const { return semester_; }
bool Course::completed() const { return completed_; }

void Course::update(const std::string& title, int credits, const std::string& grade,
                    const std::string& semester, bool completed) {
    if (title.empty()) throw std::invalid_argument("Course title is required.");
    if (credits < 1 || credits > 6) throw std::invalid_argument("Credits must be between 1 and 6.");
    if (!isValidGrade(grade)) throw std::invalid_argument("Grade must be A, B, C, D, F, or IP.");
    title_ = title;
    credits_ = credits;
    grade_ = grade;
    semester_ = semester;
    completed_ = completed;
}

double Course::gradePoints() const {
    if (grade_ == "A") return 4.0;
    if (grade_ == "B") return 3.0;
    if (grade_ == "C") return 2.0;
    if (grade_ == "D") return 1.0;
    if (grade_ == "F") return 0.0;
    return -1.0; // In-progress courses are excluded from GPA.
}

bool Course::isValidGrade(const std::string& grade) {
    return grade == "A" || grade == "B" || grade == "C" ||
           grade == "D" || grade == "F" || grade == "IP";
}