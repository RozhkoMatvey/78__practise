#include <iostream>
#include <string>
#include <vector>
#include "student_list.h"

int main() {
    std::vector<student> students;
    int choice = 0;

    while (choice != 6) {
        std::cout << "\nВыберите действие:\n"
                  << "1. Добавить студента\n"
                  << "2. Удалить запись студента\n"
                  << "3. Добавить результат экзамена\n"
                  << "4. Распечатать список сдавших предмет\n"
                  << "5. Создать отчёт успеваемости студента (в файл)\n"
                  << "6. Выйти из программы\n"
                  << "> ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Введите число от 1 до 6.\n";
            continue;
        }

        if (choice == 1) {
            std::string name, group;
            std::cout << "Введите имя студента: ";
            std::getline(std::cin >> std::ws, name);
            std::cout << "Введите номер группы: ";
            std::getline(std::cin >> std::ws, group);
            addStudent(students, name, group);
            std::cout << "Студент добавлен.\n";

        } else if (choice == 2) {
            std::string name;
            std::cout << "Введите имя студента для удаления: ";
            std::getline(std::cin >> std::ws, name);
            if (removeStudent(students, name)) {
                std::cout << "Запись студента удалена.\n";
            } else {
                std::cout << "Студент не найден.\n";
            }

        } else if (choice == 3) {
            std::string name, subject;
            int grade = 0;
            std::cout << "Введите имя студента: ";
            std::getline(std::cin >> std::ws, name);
            std::cout << "Введите название предмета: ";
            std::getline(std::cin >> std::ws, subject);
            std::cout << "Введите оценку: ";
            if (!(std::cin >> grade)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Оценка должна быть целым числом.\n";
                continue;
            }
            if (addExamResult(students, name, subject, grade)) {
                std::cout << "Результат экзамена сохранён.\n";
            } else {
                std::cout << "Студент не найден.\n";
            }

        } else if (choice == 4) {
            std::string subject;
            std::cout << "Введите название предмета: ";
            std::getline(std::cin >> std::ws, subject);
            auto passed = getStudentsBySubject(students, subject);
            if (passed.empty()) {
                std::cout << "Нет студентов, сдавших предмет \"" << subject << "\".\n";
            } else {
                std::cout << "Сдавшие \"" << subject << "\":\n";
                for (const auto& [studentName, grade] : passed) {
                    std::cout << "  " << studentName << " — " << grade << "\n";
                }
            }

        } else if (choice == 5) {
            std::string name;
            std::cout << "Введите имя студента: ";
            std::getline(std::cin >> std::ws, name);
            std::string filename = name + "_report.txt";
            if (exportStudentReport(students, name, filename)) {
                std::cout << "Отчёт сохранён в файл: " << filename << "\n";
            } else {
                std::cout << "Не удалось создать отчёт (студент не найден).\n";
            }

        } else if (choice == 6) {
            std::cout << "Выход из программы.\n";
        } else {
            std::cout << "Неверный пункт меню.\n";
        }
    }

    return 0;
}