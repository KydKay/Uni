#pragma once

#include <iostream>
#include <ProjectAlpha/DoublyLinkedList.hpp>

namespace ProjectAlpha {

// Konstruktor: Initialisiert eine leere Liste, setzt Head und Tail auf nullptr und die Elementanzahl auf 0
template <typename T>
DoublyLinkedList<T>::DoublyLinkedList() : head(nullptr), tail(nullptr), num_elements(0) {}

// Destruktor: Wird aufgerufen, wenn das List-Objekt zerstört wird (Smart Pointer übernehmen Speicherfreigabe)
template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList() {}

// Gibt die Anzahl der Elemente in der Liste zurück
template <typename T>
size_t DoublyLinkedList<T>::size() {
    return num_elements;
}

// Gibt den Zeiger auf das erste Element der Liste zurück
template <typename T>
DoublyLinkedNodePtr<T> DoublyLinkedList<T>::get_first() {
    return head;
}

// Gibt den Zeiger auf das letzte Element der Liste zurück
template <typename T>
DoublyLinkedNodePtr<T> DoublyLinkedList<T>::get_last() {
    return tail;
}

// Gibt den Nachfolger des Knotens 'p' zurück oder nullptr, wenn 'p' ungültig ist
template <typename T>
DoublyLinkedNodePtr<T> DoublyLinkedList<T>::next(const DoublyLinkedNodePtr<T>& p) {
    return p ? p->next : nullptr;
}

// Gibt den Vorgänger des Knotens 'p' zurück oder nullptr, wenn keiner existiert
template <typename T>
DoublyLinkedNodePtr<T> DoublyLinkedList<T>::prev(const DoublyLinkedNodePtr<T>& p) {
    return p ? p->prev.lock() : nullptr;  // prev ist ein weak_ptr und muss daher gelockt werden
}

// Fügt ein neues Element am Anfang der Liste ein
template <typename T>
DoublyLinkedNodePtr<T> DoublyLinkedList<T>::insert_front(const T& x) {
    // Neuer Knoten mit dem gegebenen Wert
    DoublyLinkedNodePtr<T> node = std::make_shared<DoublyLinkedNode<T>>(x);

    // Der neue Knoten zeigt auf den bisherigen Head als Nachfolger
    node->next = head;

    // Wenn die Liste nicht leer ist, wird der bisherige Head auf den neuen Knoten als Vorgänger verweisen
    if (head) {
        head->prev = node;
    }

    // Neuer Head wird der neue Knoten
    head = node;

    // Wenn die Liste vorher leer war, ist der neue Knoten auch das letzte Element
    if (!tail) {
        tail = node;
    }

    ++num_elements;
    return node;
}

// Fügt ein neues Element direkt nach dem gegebenen Knoten ein
template <typename T>
DoublyLinkedNodePtr<T> DoublyLinkedList<T>::insert_after(const DoublyLinkedNodePtr<T>& pred, const T& x) {
    if (!pred) throw std::invalid_argument("Null predecessor"); // Fehler falls der gegebene Knoten nicht existiert

    // Neuer Knoten wird erstellt
    DoublyLinkedNodePtr<T> node = std::make_shared<DoublyLinkedNode<T>>(x);

    // Neuer Knoten zeigt auf das Element nach pred
    node->next = pred->next;

    // Falls ein Nachfolger existiert, aktualisiert dieser seinen Vorgänger
    if (pred->next) {
        pred->next->prev = node;
    } else {
        // Wenn pred der letzte Knoten war, wird der neue Knoten zum tail
        tail = node;
    }

    // Neuer Knoten verweist zurück auf pred
    node->prev = pred;

    // pred zeigt nun auf den neuen Knoten
    pred->next = node;

    ++num_elements;
    return node;
}

// Entfernt das erste Element der Liste und gibt es zurück
template <typename T>
DoublyLinkedNodePtr<T> DoublyLinkedList<T>::remove_front() {
    if (!head) return nullptr; // prüft ob es einen Head gibt

    // Der aktuelle Kopf wird gespeichert
    DoublyLinkedNodePtr<T> removed = head;

    // Kopf zeigt nun auf das nächste Element
    head = head->next;

    // Wenn ein neuer Kopf existiert, wird sein prev-Zeiger gelöscht
    if (head) {
        head->prev.reset();
    } else {
        // Liste ist nun leer, tail ebenfalls zurücksetzen
        tail.reset();
    }

    --num_elements;
    return removed;
}

// Entfernt das Element, das direkt nach 'pred' kommt
template <typename T>
DoublyLinkedNodePtr<T> DoublyLinkedList<T>::remove_after(const DoublyLinkedNodePtr<T>& pred) {
    if (!pred || !pred->next) return nullptr; // prüft ob es den gegebenen Knoten gibt und dieser einen Nachfolger hat
    return remove(pred->next); // nutzt remove-Funktion
}

// Entfernt den angegebenen Knoten aus der Liste
template <typename T>
DoublyLinkedNodePtr<T> DoublyLinkedList<T>::remove(const DoublyLinkedNodePtr<T>& node) {
    if (!node) return nullptr; // prüft ob es den gegebenen Knoten gibt

    // Vorgänger und Nachfolger des Knotens ermitteln
    DoublyLinkedNodePtr<T> prev_node = node->prev.lock();
    DoublyLinkedNodePtr<T> next_node = node->next;

    // Verlinkungen aktualisieren
    if (prev_node) prev_node->next = next_node;  // wenn Vorgänger existiert, wird sein next-Zeiger auf den Nachfolger des zu entfernenden Knotens gesetzt
    else head = next_node;  // ansonsten wird der Head der Liste auf den Nachfolger gesetzt

    if (next_node) next_node->prev = prev_node;  // wenn Nachfolger existiert, wird sein prev-Zeiger auf den Vorgänger gesetzt 
    else tail = prev_node;  // ansonsten wird der Tail der Liste auf den Vorgänger gesetzt

    --num_elements;
    return node;
}

// Gibt alle Elemente der Liste in Reihenfolge aus (zu Debug-Zwecken)
template <typename T>
void DoublyLinkedList<T>::print() const {
    DoublyLinkedNodePtr<T> current = head;
    while (current) {
        std::cout << current->_data << " <-> ";
        current = current->next;
    }
    std::cout << "null" << std::endl;
}




// Interne Iterator-Implementierung

// Definiert die Implementierung eines einfachen Iterators für die Liste
template <typename T>
class DoublyLinkedList<T>::IteratorImpl : public AbstractDoublyLinkedList<T, DoublyLinkedNodePtr<T>>::Iterator {
public:
    // Konstruktor: Startet beim gegebenen Knoten
    IteratorImpl(DoublyLinkedNodePtr<T> start) : current(start) {}

    // Gibt an, ob weitere Elemente vorhanden sind
    bool has_next() const override {
        return current != nullptr;
    }

    // Gibt das aktuelle Element zurück und geht zum nächsten über
    T next() override {
        if (!current) throw std::out_of_range("No more elements"); // Fehler falls aktueller Knoten nicht gültig ist, also Ende der Liste erreicht ist
        T data = current->_data; // Zwischenspeicher des Wertes des aktuellen Knoten
        current = current->next; // Iterator geht zu nächstem Knoten
        return data;  // gibt gespeicherten Wert zurück
    }

private:
    // Aktuell betrachteter Knoten
    DoublyLinkedNodePtr<T> current;
};

// Gibt einen neuen Iterator zurück, der vom Kopf der Liste startet
template <typename T>
typename AbstractDoublyLinkedList<T, DoublyLinkedNodePtr<T>>::Iterator* DoublyLinkedList<T>::get_iterator() {
    return new IteratorImpl(head);
}

} 
