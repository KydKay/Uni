#include <gtest/gtest.h>
#include "ProjectAlpha/Stack.hpp"
#include "ProjectAlpha/Queue.hpp"

using namespace ProjectAlpha;

TEST(QueueTest, IteratorWorks) {
    Queue<std::string> q;
    q.enqueue("eins");
    q.enqueue("zwei");

    std::vector<std::string> expected = {"eins", "zwei"};
    std::vector<std::string> result;

    for (const auto& word : q) {
        result.push_back(word);
    }

    EXPECT_EQ(result, expected);
}
