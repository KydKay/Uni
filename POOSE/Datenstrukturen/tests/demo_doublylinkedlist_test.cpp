#include <gtest/gtest.h>  
#include <ProjectAlpha/DoublyLinkedList.hpp>  

using namespace ProjectAlpha;  

// Test: Einfügen von Elementen und Überprüfen der Listengröße
TEST(DoublyLinkedListTest, InsertAndSizeTest) {
    DoublyLinkedList<int> list;  // Erstellen einer leeren DoublyLinkedList für Integer-Werte

    // Zu Beginn sollte die Liste leer sein, daher erwarten wir eine Größe von 0
    EXPECT_EQ(list.size(), 0);

    // Einfügen von drei Elementen an den Anfang der Liste
    list.insert_front(1);  // Einfügen der Zahl 1
    list.insert_front(2);  // Einfügen der Zahl 2
    list.insert_front(3);  // Einfügen der Zahl 3

    // Jetzt sollte die Liste 3 Elemente enthalten, daher erwarten wir eine Größe von 3
    EXPECT_EQ(list.size(), 3);
}

// Test: Entfernen von Elementen aus der Liste
TEST(DoublyLinkedListTest, RemoveTest) {
    DoublyLinkedList<int> list;  // Erstellen einer leeren DoublyLinkedList

    // Einfügen von drei Elementen an den Anfang der Liste
    auto node1 = list.insert_front(1);
    auto node2 = list.insert_front(2);
    auto node3 = list.insert_front(3);

    // Die Liste hat nun 3 Elemente
    EXPECT_EQ(list.size(), 3);

    // Entfernen von node2 (die Zahl 2) aus der Liste
    list.remove(node2);  // Entfernen des Knotens, der den Wert 2 enthält
    EXPECT_EQ(list.size(), 2);  // Die Liste sollte jetzt 2 Elemente haben

    // Entfernen des ersten Elements (node1), also der Zahl 3
    list.remove_front();  // Entfernen des ersten Elements aus der Liste
    EXPECT_EQ(list.size(), 1);  // Die Liste sollte jetzt nur noch 1 Element haben
}

// Test: Iterator für die Liste
TEST(DoublyLinkedListTest, IteratorTest) {
    DoublyLinkedList<int> list;  // Erstellen einer leeren DoublyLinkedList

    // Einfügen von drei Elementen an den Anfang der Liste
    list.insert_front(1);
    list.insert_front(2);
    list.insert_front(3);

    // Erstellen eines Iterators, um durch die Liste zu gehen
    auto iter = list.get_iterator();

    // Der Iterator sollte beim ersten Aufruf der next()-Methode die Zahl 3 zurückgeben
    EXPECT_EQ(iter->next(), 3);

    // Der Iterator sollte beim nächsten Aufruf die Zahl 2 zurückgeben
    EXPECT_EQ(iter->next(), 2);

    // Der Iterator sollte beim nächsten Aufruf die Zahl 1 zurückgeben
    EXPECT_EQ(iter->next(), 1);

    // Wenn der Iterator keine weiteren Elemente mehr hat, wird eine Ausnahme geworfen
    EXPECT_THROW(iter->next(), std::out_of_range);

    // Speicherbereinigung, da der Iterator mit `new` erstellt wurde
    delete iter;
}

// Test: Einfügen nach einem bestimmten Knoten und Entfernen des nächsten Knotens
TEST(DoublyLinkedListTest, RemoveAfterTest) {
    DoublyLinkedList<int> list;  // Erstellen einer leeren DoublyLinkedList

    // Einfügen von zwei Elementen an den Anfang der Liste
    auto node1 = list.insert_front(1);
    auto node2 = list.insert_front(2);

    // Einfügen eines Elements nach node1 (zwischen node1 und node2)
    list.insert_after(node1, 3);  // Einfügen der Zahl 3 nach dem Knoten mit der Zahl 1

    // Die Liste hat nun 3 Elemente
    EXPECT_EQ(list.size(), 3);

    // Entfernen des Knotens nach node1 (d.h. der Knoten mit der Zahl 3)
    list.remove_after(node1);  // Entfernen des Knotens, der den Wert 3 enthält

    // Jetzt sollte die Liste nur noch 2 Elemente haben
    EXPECT_EQ(list.size(), 2);
}
