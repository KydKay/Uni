#pragma once

#include <utility>   // Für std::pair
#include <cstddef>   // Für std::size_t

namespace ProjectAlpha {

/**
 * @brief
 * Abstrakte Basisklasse (Interface) für eine Priority Queue.
 * 
 * Templateparameter:
 * - T: Typ der gespeicherten Elemente.
 */
template<typename T>
class Abstract_PriorityQueue {
public:
    virtual ~Abstract_PriorityQueue() = default; // Virtueller Destruktor, für korrektes Löschen über Basisklasse

    /// Gibt Anzahl der Elemente in der Priority Queue zurück.
    virtual std::size_t size() const = 0;

    /// Gibt das Element mit höchster Priorität zurück (ohne löschen).
    virtual const T& firstElement() const = 0;

    /// Fügt ein neues Element zusammen mit einer numerischen Priorität ein.
    virtual void insert(const T& element, int priority) = 0;

    /// Entfernt und gibt das Element mit höchster Priorität zurück.
    virtual T pop_max() = 0;

    /**
     * @brief
     * Inneres Interface für einen Iterator über die Queue.
     * (für durchlaufen)
     */
    struct Iterator {
        virtual ~Iterator() = default;

        /// Gibt zurück, ob noch weitere Elemente vorhanden sind.
        virtual bool hasNext() const = 0;

        /// Gibt das nächste Element zurück.
        virtual const T& next() = 0;
    };

    /// Liefert einen neuen Iterator für die Priority Queue.
    virtual Iterator* createIterator() const = 0;
};

} 
