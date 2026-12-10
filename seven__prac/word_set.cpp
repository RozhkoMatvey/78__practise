#include "word_set.h"
#include <stdexcept>

void addWord(std::set<std::string>& mySet, const std::string& word) {
    mySet.insert(word);
}

bool checkWord(const std::set<std::string>& mySet, const std::string& name) {
    if (mySet.count(name) == 0) {
        throw std::invalid_argument(name);
    }
    return true;
}

std::string toCsv(const std::set<std::string>& mySet) {
    std::string result;
    for (const auto& element : mySet) {
        if (!result.empty()) {
            result += ",";
        }
        result += element;
    }
    return result;
}