#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "student.h"
#include "student_list.h"

// Тесты для класса student
TEST(StudentClassTests, ConstructorAndGettersWork) {
    student s("Ivanov", "1-MD-10");
    EXPECT_EQ(s.getName(), "Ivanov");
    EXPECT_EQ(s.getGroup(), "1-MD-10");
    EXPECT_TRUE(s.grades.empty());
}

TEST(StudentClassTests, GradesMapReadAndWrite) {
    student s("Petrov", "1-MD-10");
    s.grades["Math"] = 4;
    s.grades["Physics"] = 5;
    s.grades["Math"] = 5; // проверка перезаписи

    EXPECT_EQ(s.grades.size(), 2);
    EXPECT_EQ(s.grades["Math"], 5);
    EXPECT_EQ(s.grades["Physics"], 5);
}

// Тесты для функции, возвращающей оценку студента по заданному предмету
TEST(StudentGradeTests, ReturnsCorrectGrade) {
    std::vector<student> students;
    addStudent(students, "Ivanov", "1-MD-10");
    addExamResult(students, "Ivanov", "C++", 5);

    EXPECT_EQ(getStudentGrade(students, "Ivanov", "C++"), 5);
}

TEST(StudentGradeTests, ThrowsWhenStudentNotFound) {
    std::vector<student> students;
    addStudent(students, "Ivanov", "1-MD-10");

    EXPECT_THROW(getStudentGrade(students, "Sidorov", "C++"), std::invalid_argument);
}

TEST(StudentGradeTests, ThrowsWhenSubjectNotFound) {
    std::vector<student> students;
    addStudent(students, "Ivanov", "1-MD-10");
    addExamResult(students, "Ivanov", "C++", 5);

    EXPECT_THROW(getStudentGrade(students, "Ivanov", "History"), std::invalid_argument);
}

// Тесты для остальных операций со списком
TEST(StudentListTests, AddRemoveAndFilterBySubject) {
    std::vector<student> students;
    addStudent(students, "Ivanov", "1-MD-10");
    addStudent(students, "Petrov", "1-MD-10");
    addExamResult(students, "Ivanov", "Math", 5);
    addExamResult(students, "Petrov", "Math", 4);

    auto mathList = getStudentsBySubject(students, "Math");
    ASSERT_EQ(mathList.size(), 2);
    EXPECT_EQ(mathList[0].first, "Ivanov");
    EXPECT_EQ(mathList[0].second, 5);

    EXPECT_TRUE(removeStudent(students, "Ivanov"));
    EXPECT_FALSE(removeStudent(students, "Unknown"));
    EXPECT_EQ(students.size(), 1);
}

TEST(StudentListTests, ExportReportCreatesFileWithGrades) {
    std::vector<student> students;
    addStudent(students, "Smirnov", "1-MD-10");
    addExamResult(students, "Smirnov", "Physics", 5);

    const std::string filename = "test_smirnov_report.txt";
    EXPECT_TRUE(exportStudentReport(students, "Smirnov", filename));

    std::ifstream in(filename);
    ASSERT_TRUE(in.is_open());
    std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    in.close();
    std::remove(filename.c_str());

    EXPECT_NE(content.find("Smirnov"), std::string::npos);
    EXPECT_NE(content.find("Physics: 5"), std::string::npos);
}