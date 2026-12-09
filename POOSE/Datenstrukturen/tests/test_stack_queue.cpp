#include <gtest/gtest.h>
#include "ProjectAlpha/Stack.hpp"
#include "ProjectAlpha/Queue.hpp"

using namespace ProjectAlpha;

TEST(StackTest, PushTopPop) {
    Stack<int> s;
    s.push(10);
    s.push(20);
    EXPECT_EQ(s.top(), 20);
    s.pop();
    EXPECT_EQ(s.top(), 10);
    s.pop();
    EXPECT_TRUE(s.isEmpty());
    EXPECT_THROW(s.pop(), std::out_of_range);
    
}

TEST(QueueTest, EnqueueFrontDequeue) {
    Queue<int> q;
    q.enqueue(1);
    q.enqueue(2);
    EXPECT_EQ(q.front(), 1);
    q.dequeue();
    EXPECT_EQ(q.front(), 2);
    q.dequeue();
    EXPECT_TRUE(q.isEmpty());
    EXPECT_THROW(q.dequeue(), std::out_of_range);
}
