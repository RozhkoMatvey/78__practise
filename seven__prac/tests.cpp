#include <gtest/gtest.h>
#include <stdexcept>
#include "word_set.h"

TEST(WordSetTests, AddWordAddsUniqueElements) {
    std::set<std::string> mySet;
    addWord(mySet, "apple");
    addWord(mySet, "banana");
    addWord(mySet, "apple"); 

    EXPECT_EQ(mySet.size(), 2);
    EXPECT_EQ(mySet.count("apple"), 1);
    EXPECT_EQ(mySet.count("banana"), 1);
}

TEST(WordSetTests, CheckWordFindsExistingWord) {
    std::set<std::string> mySet = {"cat", "dog"};
    EXPECT_TRUE(checkWord(mySet, "cat"));
}

TEST(WordSetTests, CheckWordThrowsWhenMissing) {
    std::set<std::string> mySet = {"cat", "dog"};
    EXPECT_THROW(checkWord(mySet, "bird"), std::invalid_argument);
}

TEST(WordSetTests, ToCsvHandlesEmptySet) {
    std::set<std::string> emptySet;
    EXPECT_EQ(toCsv(emptySet), "");
}

TEST(WordSetTests, ToCsvFormatsSortedCommaSeparatedString) {
    std::set<std::string> mySet = {"zebra", "apple", "mango"};
    EXPECT_EQ(toCsv(mySet), "apple,mango,zebra");
}