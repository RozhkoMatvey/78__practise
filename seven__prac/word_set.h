#pragma once
#include <set>
#include <string>

void addWord(std::set<std::string>& mySet, const std::string& word);
bool checkWord(const std::set<std::string>& mySet, const std::string& name);
std::string toCsv(const std::set<std::string>& mySet);