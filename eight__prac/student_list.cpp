#include "student_list.h"
#include <algorithm>
#include <fstream>
#include <stdexcept>

void addStudent(std::vector<student>& students, const std::string& name, const std::string& group) {
    students.emplace_back(name, group);
}

bool removeStudent(std::vector<student>& students, const std::string& name) {
    auto it = std::remove_if(students.begin(), students.end(),
                             [&name](const student& s) { return s.getName() == name; });
    if (it == students.end()) {
        return false;
    }
    students.erase(it, students.end());
    return true;
}

bool addExamResult(std::vector<student>& students, const std::string& studentName,
                   const std::string& subject, int grade) {
    for (auto& s : students) {
        if (s.getName() == studentName) {
            s.grades[subject] = grade;
            return true;
        }
    }
    return false;
}

int getStudentGrade(const std::vector<student>& students, const std::string& studentName,
                    const std::string& subject) {
    for (const auto& s : students) {
        if (s.getName() == studentName) {
            auto it = s.grades.find(subject);
            if (it == s.grades.end()) {
                throw std::invalid_argument("Предмет не найден: " + subject);
            }
            return it->second;
        }
    }
    throw std::invalid_argument("Студент не найден: " + studentName);
}

std::vector<std::pair<std::string, int>> getStudentsBySubject(
    const std::vector<student>& students, const std::string& subject) {
    std::vector<std::pair<std::string, int>> result;
    for (const auto& s : students) {
        auto it = s.grades.find(subject);
        if (it != s.grades.end()) {
            result.emplace_back(s.getName(), it->second);
        }
    }
    return result;
}

bool exportStudentReport(const std::vector<student>& students, const std::string& studentName,
                         const std::string& filename) {
    for (const auto& s : students) {
        if (s.getName() == studentName) {
            std::ofstream out(filename);
            if (!out.is_open()) {
                return false;
            }
            out << "Студент: " << s.getName() << "\n";
            out << "Группа: " << s.getGroup() << "\n";
            out << "Сданные предметы:\n";
            if (s.grades.empty()) {
                out << "  Нет сданных предметов\n";
            } else {
                for (const auto& [subject, grade] : s.grades) {
                    out << "  " << subject << ": " << grade << "\n";
                }
            }
            return true;
        }
    }
    return false;
}