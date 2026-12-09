#include <ProjectAlpha/DoublyLinkedList.hpp>
#include <iostream>

using namespace ProjectAlpha;

int main() {
    DoublyLinkedList<int> list;

    // Einfügen von Elementen in die Liste
    list.insert_front(1);
    list.insert_front(2);
    list.insert_front(3);
    list.insert_after(list.get_first(), 4);

    list.print(); // Ausgeben der Liste

    
    // ersten und letzten Knoten ausgeben
    DoublyLinkedNodePtr<int> first = list.get_first();
    DoublyLinkedNodePtr<int> last = list.get_last();

    std::cout << "First node: " << first->_data << std::endl;
    std::cout << "Last node: " << last->_data << std::endl;

    // Entfernen von Knoten
    list.remove_front();
    list.remove(last);

    list.print(); // Ausgeben der Liste

    // Iterator Verwendung, einmal durchlaufen
    auto iter = list.get_iterator();
    while (iter->has_next()) {
        std::cout << iter->next() << " ";
    }
    std::cout << std::endl;

    delete iter;

    return 0;
}
