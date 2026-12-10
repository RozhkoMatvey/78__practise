#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include "word_set.h"

int main() {
    std::set<std::string> mySet;
    int choice = 0;

    while (choice != 4) {
        std::cout << "\nВыберите действие:\n"
                  << "1. Добавить слово\n"
                  << "2. Проверить наличие слова\n"
                  << "3. Распечатать множество\n"
                  << "4. Выйти из программы\n"
                  << "> ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Введите число от 1 до 4.\n";
            continue;
        }

        if (choice == 1) {
            std::string word;
            std::cout << "Введите слово: ";
            std::cin >> word;
            addWord(mySet, word);
            std::cout << "Слово добавлено.\n";
        } else if (choice == 2) {
            std::string name;
            std::cout << "Введите слово для проверки: ";
            std::cin >> name;
            try {
                checkWord(mySet, name);
                std::cout << "Слово \"" << name << "\" найдено в множестве.\n";
            } catch (const std::invalid_argument& e) {
                std::cout << "Исключение invalid_argument: слова \"" << e.what() << "\" нет в множестве.\n";
            }
        } else if (choice == 3) {
            std::string csv = toCsv(mySet);
            if (csv.empty()) {
                std::cout << "Множество пусто.\n";
            } else {
                std::cout << "Содержимое (CSV): " << csv << "\n";
            }
        } else if (choice == 4) {
            std::cout << "Выход из программы.\n";
        } else {
            std::cout << "Неверный пункт меню.\n";
        }
    }

    return 0;
}