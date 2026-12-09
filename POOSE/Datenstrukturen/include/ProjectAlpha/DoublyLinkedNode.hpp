#pragma once

#include <memory>  // Für std::shared_ptr und std::weak_ptr

namespace ProjectAlpha {

/**
 * @brief Eine Vorlage (Template) für einen Knoten in einer doppelt verketteten Liste.
 * 
 * Jeder Knoten speichert ein Element vom Typ T und zeigt sowohl auf den nächsten als auch 
 * auf den vorherigen Knoten der Liste. Diese Struktur wird typischerweise in einer 
 * doppelt verketteten Liste verwendet.
 * 
 * @tparam T Der Typ der Daten, die im Knoten gespeichert werden.
 */
template <typename T>
class DoublyLinkedNode {
public:
    // Konstruktor: Initialisiert den Knoten mit dem gegebenen Datenwert
    // Die Zeiger auf die Nachbar-Knoten werden standardmäßig auf nullptr gesetzt (durch Smart Pointer)
    DoublyLinkedNode(T data);

    // Der tatsächliche Inhalt des Knotens (die gespeicherten Nutzdaten)
    T _data;

    // Zeiger auf den nächsten Knoten in der Liste
    // shared_ptr wird verwendet, durch starke Besitzbeziehung zum nächsten Knoten 
    std::shared_ptr<DoublyLinkedNode<T>> next;

    // Zeiger auf den vorherigen Knoten in der Liste
    // weak_ptr wird verwendet, um zirkuläre Referenzen zwischen Knoten zu vermeiden
    std::weak_ptr<DoublyLinkedNode<T>> prev;
};

// Ein Alias für shared_ptr auf einen DoublyLinkedNode.
template <typename T>
using DoublyLinkedNodePtr = std::shared_ptr<DoublyLinkedNode<T>>;
}

#include <ProjectAlpha/DoublyLinkedNode.ipp>