#include <gtest/gtest.h>
#include <ProjectAlpha/Hashende_menge.hpp>

using namespace ProjectAlpha;

// Testet die insert, remove, size und auch die rehash funktion
TEST(HashendeMengeTest,Test1) {
    Hashende_menge<int> menge;
    ASSERT_EQ(menge.size(), 4);
    menge.insert(239847);
    menge.insert(29847);
    menge.insert(6754);
    menge.insert(986);
    menge.insert(34);
    menge.insert(8);
    ASSERT_EQ(menge.size(),16);
    menge.remove(8);
    menge.remove(34);
    menge.remove(986);
    ASSERT_EQ(menge.size(),8);
}

// Testet die Contain Funktion
TEST(HashendeMengeTest, Test2){
    Hashende_menge<int> menge;
    menge.insert(1);
    ListNodePtr<int> node1 = menge.get(1);
    ASSERT_EQ(menge.contains(1), true);
    ASSERT_EQ(menge.get(1), node1);
}

// Testet ob die Funktionen mit einem überladenen Konstruktor auch funktionieren
TEST(HashendeMengeTest, Test3){
    Hashende_menge<int> menge(2, 1, 0.5);
    ASSERT_EQ(menge.size(), 2);
    menge.insert(1);
    ASSERT_EQ(menge.size(), 2);
    menge.insert(2);
    ASSERT_EQ(menge.size(), 4);
    menge.remove(2);
    ASSERT_EQ(menge.size(), 2);
}