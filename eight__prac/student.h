#pragma once
#include <map>
#include <string>

class student {
protected:
    std::string name;
    std::string group;

public:
    std::map<std::string, int> grades;

    student(const std::string& name, const std::string& group);

    std::string getName() const;
    std::string getGroup() const;
};