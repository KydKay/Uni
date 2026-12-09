#pragma once 

#include "Abstract_PriorityQueue.hpp" // erbt von Interface
#include <vector>      // interne Speicherung des Heaps
#include <utility>     // std::pair
#include <cstddef>     // std::size_t
#include <stdexcept>   // Fehlerbehandlungen

namespace ProjectAlpha {

/**
 * @brief
 * Implementierung einer Priority Queue
 * basierend auf  binärem Max-Heap
 * 
 * @tparam T Typ der gespeicherten Elemente.
 */
template<typename T>
class MaxHeapPriorityQueue : public Abstract_PriorityQueue<T> {
private:
    std::vector<std::pair<T, int>> heap; // Vektor für (Element, Priorität)-Paare

    
    // Stellt Heap-Eigenschaft nach dem Einfügen wieder her (nach oben schieben).
    // index: Position vom neu eingefügten Element.
    void heapifyUp(std::size_t index);

    // Stellt Heap-Eigenschaft nach dem Entfernen wieder her (Element nach unten schieben).
    // index: Position vom Wurzelelement.
    void heapifyDown(std::size_t index);

public:
    MaxHeapPriorityQueue() = default;  // Standardkonstruktor zum korrekten Starten, erzeugt leeren Heap
    ~MaxHeapPriorityQueue() = default; // Standarddestruktor um Ressourcen freizugeben, automatische Freigabe

    // gibt die Anzahl der Elemente im Heap zurück.
    std::size_t size() const override;

    // gibt das Element mit höchster Priorität zurück.
    const T& firstElement() const override;

    // Fügt ein neues Element mit zugehöriger Priorität in den Heap ein.
    // element: Das einzufügende Element.
    // priority: Seine Priorität.
    void insert(const T& element, int priority) override;

    // Entfernt und gibt das Element mit höchster Priorität aus.
    T pop_max() override;

    // Iterator für Level-Order-Durchläufe des Heaps.
    class HeapIterator;

    // Erstellt einen neuen Iterator, der die Elemente in Level-Order durchläuft.
    // gibt Zeiger auf den neuen Iterator zurück.
    typename Abstract_PriorityQueue<T>::Iterator* createIterator() const override;
};

/**
 * @brief
 * Interner Iterator für die MaxHeapPriorityQueue.
 * durchläuft den Heap-Eintrag-Vektor linear (Level-Order).
 */
template<typename T>
class MaxHeapPriorityQueue<T>::HeapIterator : public Abstract_PriorityQueue<T>::Iterator {
private:
    const std::vector<std::pair<T, int>>& data; // Referenz auf den Heap-Datenvektor
    std::size_t index = 0; // Aktuelle Position im Vektor

public:
    // Konstruktor
    // heapData: Referenz auf den Vektor, der die Heapelemente enthält.
    HeapIterator(const std::vector<std::pair<T, int>>& heapData);

    
    // Prüft, ob noch Elemente zum Iterieren vorhanden sind.
    // gibt true zurück, wenn weitere Elemente existieren.
    bool hasNext() const override;

    // Liefert das nächste Element im Level-Order-Durchlauf.
    // gibt Referenz auf das nächste Element zurück.
    const T& next() override;
};

} 


#include "MaxHeapPriorityQueue.ipp"
