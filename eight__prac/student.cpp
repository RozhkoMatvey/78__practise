#include "student.h"

student::student(const std::string& name, const std::string& group)
    : name(name), group(group) {}

std::string student::getName() const {
    return name;
}

std::string student::getGroup() const {
    return group;
}