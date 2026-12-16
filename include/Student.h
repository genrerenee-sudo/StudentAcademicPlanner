#pragma once

#include "Course.h"
#include <string>
#include <vector>

class Student {
private:
    std::string name_;
    std::string studentId_;
    std::vector<Course> courses_;

public:
    Student(const std::string& name, const std::string& studentId);

    const std::string& name() const;
    const std::string& studentId() const;
    const std::vector<Course>& courses() const;

    bool addCourse(const Course& course);
    bool removeCourse(const std::string& code);
    Course* findCourse(const std::string& code);
    const Course* findCourse(const std::string& code) const;

    double gpa() const;
    int completedCredits() const;
    int inProgressCredits() const;
};