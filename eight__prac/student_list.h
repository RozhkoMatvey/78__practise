#pragma once
#include <string>
#include <utility>
#include <vector>
#include "student.h"

void addStudent(std::vector<student>& students, const std::string& name, const std::string& group);
bool removeStudent(std::vector<student>& students, const std::string& name);
bool addExamResult(std::vector<student>& students, const std::string& studentName,
                   const std::string& subject, int grade);
int getStudentGrade(const std::vector<student>& students, const std::string& studentName,
                    const std::string& subject);
std::vector<std::pair<std::string, int>> getStudentsBySubject(
    const std::vector<student>& students, const std::string& subject);
bool exportStudentReport(const std::vector<student>& students, const std::string& studentName,
                         const std::string& filename);