#pragma once

#include <ProjectAlpha/DoublyLinkedNode.hpp>
#include <ProjectAlpha/AbstractDoublyLinkedList.hpp>
#include <stdexcept>

namespace ProjectAlpha {

/**
 * @brief Konkrete Implementierung einer doppelt verketteten Liste.
 * 
 * Diese Klasse implementiert die grundlegende Funktionalität einer doppelt verketteten Liste,
 * inklusive Einfügen, Entfernen, Zugriff auf Elemente sowie Iteration.
 * 
 * @tparam T Der Datentyp der Elemente in der Liste.
 */
template <typename T>
class DoublyLinkedList : public AbstractDoublyLinkedList<T, DoublyLinkedNodePtr<T>> {
public:
    // Konstruktor: Initialisiert eine leere Liste
    DoublyLinkedList();

    // Destruktor: Gibt alle Listenelemente (Knoten) korrekt frei
    ~DoublyLinkedList();

    // Gibt die aktuelle Anzahl der Elemente in der Liste zurück
    size_t size() override;

    // Gibt einen Zeiger auf den ersten Knoten der Liste zurück
    DoublyLinkedNodePtr<T> get_first() override;

    // Gibt einen Zeiger auf den letzten Knoten der Liste zurück
    DoublyLinkedNodePtr<T> get_last() override;

    // Gibt den Nachfolgeknoten eines gegebenen Knotens zurück
    DoublyLinkedNodePtr<T> next(const DoublyLinkedNodePtr<T>& p) override;

    // Gibt den Vorgängerknoten eines gegebenen Knotens zurück
    DoublyLinkedNodePtr<T> prev(const DoublyLinkedNodePtr<T>& p) override;

    // Fügt ein neues Element am Anfang der Liste ein
    DoublyLinkedNodePtr<T> insert_front(const T& x) override;

    // Fügt ein neues Element nach dem angegebenen Vorgängerknoten ein
    DoublyLinkedNodePtr<T> insert_after(const DoublyLinkedNodePtr<T>& pred, const T& x) override;

    // Entfernt das erste Element der Liste
    DoublyLinkedNodePtr<T> remove_front() override;

    // Entfernt den Knoten direkt nach dem angegebenen Vorgängerknoten
    DoublyLinkedNodePtr<T> remove_after(const DoublyLinkedNodePtr<T>& pred) override;

    // Entfernt einen beliebigen angegebenen Knoten aus der Liste
    DoublyLinkedNodePtr<T> remove(const DoublyLinkedNodePtr<T>& node) override;

    // Gibt alle Elemente der Liste auf der Konsole aus (zur Fehlersuche oder Demonstration)
    void print() const override;

    // Gibt einen Iterator zurück, mit dem man über die Liste iterieren kann
    typename AbstractDoublyLinkedList<T, DoublyLinkedNodePtr<T>>::Iterator* get_iterator() override;

private:
    // Interne Iterator-Implementierung (Details in .ipp-Datei)
    class IteratorImpl;

    // Zeiger auf den ersten Knoten der Liste 
    DoublyLinkedNodePtr<T> head;

    // Zeiger auf den letzten Knoten der Liste 
    DoublyLinkedNodePtr<T> tail;

    // Anzahl der aktuell in der Liste gespeicherten Elemente
    size_t num_elements;
};

} 

#include <ProjectAlpha/DoublyLinkedList.ipp>