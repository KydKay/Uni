#include <iostream>
#include <ProjectAlpha/MaxHeapPriorityQueue.hpp> // Priority Queue laden

using namespace ProjectAlpha; 

int main() {
    // Priority Queue für Strings erzeugen
    MaxHeapPriorityQueue<std::string> queue;

    // Einfügen einiger Elemente mit verschiedenen Prioritäten
    std::cout << "Füge Elemente hinzu:\n";
    queue.insert("Apfel", 5);
    queue.insert("Banane", 2);
    queue.insert("Kirsche", 8);
    queue.insert("Dattel", 3);
    queue.insert("Erdbeere", 7);

    // Anzeigen der aktuellen Queue-Größe
    std::cout << "Aktuelle Größe: " << queue.size() << "\n";

    // Ermitteln und Anzeigen des Elements mit der höchsten Priorität
    std::cout << "Element mit höchster Priorität: " << queue.firstElement() << "\n";

    // Durchlaufen aller Elemente in Levelorder
    std::cout << "\nAlle Elemente in Level-Order:\n";

    Abstract_PriorityQueue<std::string>::Iterator* it = queue.createIterator();
    while (it->hasNext()) {
        std::cout << "- " << it->next() << "\n";
    }
    delete it; // Iterator am Ende löschen, da mit 'new' erzeugt

    // Entfernen und Anzeigen der Elemente in absteigender Prioritätsreihenfolge
    std::cout << "\nEntferne Elemente nach Priorität:\n";
    while (queue.size() > 0) {
        std::cout << "- " << queue.pop_max() << "\n";
    }

    // Queue ist jetzt leer
    std::cout << "Finale Größe: " << queue.size() << "\n";

    return 0;
}
