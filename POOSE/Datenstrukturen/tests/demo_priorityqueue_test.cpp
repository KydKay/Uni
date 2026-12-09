#include <gtest/gtest.h>
#include <ProjectAlpha/MaxHeapPriorityQueue.hpp> 

using namespace ProjectAlpha; 

// Test 1: Verhalten bei leerer Queue
TEST(PriorityQueueTest, EmptyQueueThrows) {
    MaxHeapPriorityQueue<std::string> queue;

    EXPECT_EQ(queue.size(), 0);

    // firstElement und pop_max sollen auf leerer Queue eine Ausnahme werfen
    EXPECT_THROW(queue.firstElement(), std::runtime_error);
    EXPECT_THROW(queue.pop_max(), std::runtime_error);
}

// Test 2: Einfügen und Abrufen des Elements mit höchster Priorität
TEST(PriorityQueueTest, InsertAndFirstElement) {
    MaxHeapPriorityQueue<std::string> queue;
    
    queue.insert("Apfel", 5);
    queue.insert("Banane", 10);

    // Banane sollte das Element mit der höchsten Priorität sein
    EXPECT_EQ(queue.firstElement(), "Banane");
}

// Test 3: Elemente entfernen in der richtigen Reihenfolge
TEST(PriorityQueueTest, PopMaxOrder) {
    MaxHeapPriorityQueue<int> queue;
    
    queue.insert(1, 1);
    queue.insert(2, 3);
    queue.insert(3, 2);

    // Elemente sollten in absteigender Priorität entfernt werden
    EXPECT_EQ(queue.pop_max(), 2);
    EXPECT_EQ(queue.pop_max(), 3);
    EXPECT_EQ(queue.pop_max(), 1);

    // Danach sollte die Queue leer sein
    EXPECT_EQ(queue.size(), 0);
}

// Test 4: Iterator liefert alle Elemente
TEST(PriorityQueueTest, IteratorWorks) {
    MaxHeapPriorityQueue<std::string> queue;
    
    queue.insert("A", 3);
    queue.insert("B", 5);
    queue.insert("C", 1);

    Abstract_PriorityQueue<std::string>::Iterator* it = queue.createIterator();
    std::vector<std::string> elements;
    
    while (it->hasNext()) {
        elements.push_back(it->next()); // alle Elemente in Verktor übertragen, um zu prüfen ob alle da sind
    }
    delete it; // Speicher aufräumen

    // Es sollten genau 3 Elemente vorhanden sein
    EXPECT_EQ(elements.size(), 3);

    // Inhalt prüfen, ob alle Elemente im Vektor sind (Reihenfolge ist Levelorder, kann aber variieren, deshalb nur Größe geprüft)
    EXPECT_TRUE(
        std::find(elements.begin(), elements.end(), "A") != elements.end()
    );
    EXPECT_TRUE(
        std::find(elements.begin(), elements.end(), "B") != elements.end()
    );
    EXPECT_TRUE(
        std::find(elements.begin(), elements.end(), "C") != elements.end()
    );
}

// Test 5: Negative Prioritäten abfangen
TEST(PriorityQueueTest, NegativePriorityThrows) {
    MaxHeapPriorityQueue<std::string> queue;

    // Einfügen eines Elements mit negativer Priorität sollte Exception werfen
    EXPECT_THROW(queue.insert("Apfel", -5), std::invalid_argument);
}

// Test 6: Größe korrekt nach Operationen
TEST(PriorityQueueTest, SizeAfterOperations) {
    MaxHeapPriorityQueue<int> queue;
    
    EXPECT_EQ(queue.size(), 0);

    queue.insert(10, 10);
    queue.insert(20, 20);
    EXPECT_EQ(queue.size(), 2);

    queue.pop_max();
    EXPECT_EQ(queue.size(), 1);

    queue.pop_max();
    EXPECT_EQ(queue.size(), 0);
}

// Test 7: Iterator auf leerer Queue
TEST(PriorityQueueTest, IteratorOnEmptyQueue) {
    MaxHeapPriorityQueue<std::string> queue;

    Abstract_PriorityQueue<std::string>::Iterator* it = queue.createIterator();
    EXPECT_FALSE(it->hasNext());
    delete it;
}

// Test 8: Stabilität bei gleichen Prioritäten 
TEST(PriorityQueueTest, SamePriorityElements) {
    MaxHeapPriorityQueue<std::string> queue;
    
    queue.insert("A", 5);
    queue.insert("B", 5);
    queue.insert("C", 5);

    std::vector<std::string> results;
    results.push_back(queue.pop_max());
    results.push_back(queue.pop_max());
    results.push_back(queue.pop_max());

    // Alle Elemente müssen vorhanden sein
    EXPECT_TRUE(
        std::find(results.begin(), results.end(), "A") != results.end()
    );
    EXPECT_TRUE(
        std::find(results.begin(), results.end(), "B") != results.end()
    );
    EXPECT_TRUE(
        std::find(results.begin(), results.end(), "C") != results.end()
    );
}
