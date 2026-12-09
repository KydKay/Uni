#pragma once
#include <ProjectAlpha/ListNode.hpp>

namespace ProjectAlpha {
    template <class T, class NodePtr>
    class AbstractList {
    public:
        // Destruktor für Liste
        virtual ~AbstractList() = default;
        // Gibt größe der Liste zurück
        virtual size_t size() = 0;
        // Gibt das Erste Element der Liste zurück
        virtual NodePtr get_first() = 0;
        // Gibt das nächste Elemente nach einem Pointer zurück
        virtual NodePtr next(const NodePtr&) = 0;
        // Fügt ein Element an den Anfang der Liste eine
        virtual NodePtr insert_front(const T& x) = 0;
        // Fügt ein Element nach einem Pointer ein
        virtual NodePtr insert_after(const NodePtr& pred, const T& x) = 0;
        // Entfernt das Element am anfang der Liste
        virtual NodePtr remove_front() = 0;
        // Entfernt ein Element nach eine Pointer
        virtual NodePtr remove_after(const NodePtr& pred) = 0;
        // Druckt die Liste
        virtual void print() const = 0;

        class ListIterator{
            public: 
            // Destruktor für Iterator
            virtual ~ListIterator() = default;  
            // Iterator geht zum nächsten Element und gibt das aus
            virtual ListIterator& operator++() = 0;
            // Gibt Element aus und geht zum nächsten
            virtual ListIterator operator++(int) = 0;
            // Vergleicht zwei Iteratoren
            virtual bool operator==(const ListIterator& other) const = 0;
            virtual bool operator!=(const ListIterator& other) const = 0;
            // Gibt Element aus 
            virtual const T& operator*() const = 0;
            };
    };
    
    }
    
