#pragma once

#include "Student.h"
#include <string>

class Storage {
public:
    static bool save(const Student& student, const std::string& filename);
    static bool load(Student& student, const std::string& filename);
};