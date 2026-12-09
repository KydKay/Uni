#pragma once


#include <ProjectAlpha/AbstractList.hpp>


namespace ProjectAlpha {

/**
 * @brief Abstrakte Basisklasse für eine doppelt verkettete Liste.
 * 
 * @tparam T Der Datentyp der Elemente in der Liste.
 * @tparam NodePtr Der Typ eines Zeigers (z. B. Smart Pointer) auf einen Listenknoten.
 */
template <typename T, typename NodePtr>
class AbstractDoublyLinkedList : public AbstractList<T, NodePtr> {
public:
    // Gibt einen Zeiger auf das letzte Element der Liste zurück
    virtual NodePtr get_last() = 0;

    // Gibt den Vorgängerknoten eines gegebenen Knotens zurück
    // Ermöglicht Rückwärtsnavigation innerhalb der doppelt verketteten Liste
    virtual NodePtr prev(const NodePtr& p) = 0;

    // Entfernt den angegebenen Knoten aus der Liste
    // Gibt einen Zeiger auf den Nachfolgeknoten zurück (oder nullptr, wenn keiner existiert)
    virtual NodePtr remove(const NodePtr& node) = 0;

    // Innere Klasse zur Definition eines Iterators über die Listenelemente
    // Ermöglicht das Durchlaufen der Liste ohne Kenntnis der Implementierungsdetails
    class Iterator {
    public:
        // Virtueller Destruktor für saubere Ressourcenfreigabe bei Vererbung
        virtual ~Iterator() = default;

        // Gibt zurück, ob noch ein weiteres Element existiert
        virtual bool has_next() const = 0;

        // Gibt das nächste Element zurück und bewegt den Iterator weiter
        virtual T next() = 0;
    };

    // Gibt einen Zeiger auf ein neues Iterator-Objekt zurück
    // Ermöglicht externen Code das Iterieren über die Liste
    virtual Iterator* get_iterator() = 0;
};

} 
