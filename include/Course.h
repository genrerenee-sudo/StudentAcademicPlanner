#pragma once

#include <string>

class Course {
private:
    std::string code_;
    std::string title_;
    int credits_;
    std::string grade_;
    std::string semester_;
    bool completed_;

public:
    Course(const std::string& code, const std::string& title, int credits,
           const std::string& grade, const std::string& semester, bool completed);

    const std::string& code() const;
    const std::string& title() const;
    int credits() const;
    const std::string& grade() const;
    const std::string& semester() const;
    bool completed() const;

    void update(const std::string& title, int credits, const std::string& grade,
                const std::string& semester, bool completed);
    double gradePoints() const;
    static bool isValidGrade(const std::string& grade);
};