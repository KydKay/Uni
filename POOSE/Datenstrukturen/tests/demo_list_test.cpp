#include <gtest/gtest.h>
#include <ProjectAlpha/List.hpp>


using namespace ProjectAlpha;

// Testet size, insert, und remove funktionen
TEST(ListTest, Test1) {
    List<int> list;
    ASSERT_EQ(list.size(),0);
    auto node3 = list.insert_front(3);
    ASSERT_EQ(list.size(),1);
    
    auto node2 = list.insert_front(2);
    auto node1 = list.insert_front(1);
    ASSERT_EQ(list.size(),3);
    list.remove_front();
    ASSERT_EQ(list.size(),2);
    auto iter = list.begin();
    iter++;
    ASSERT_EQ(*iter,3);
    auto node1neu = list.insert_after(node2,1);
    iter = list.begin();
    iter++;
    ASSERT_EQ(*iter, 1);
}


