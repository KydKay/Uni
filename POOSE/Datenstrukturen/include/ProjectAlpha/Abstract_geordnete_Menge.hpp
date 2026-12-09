#pragma once

namespace ProjectAlpha{


/**
 * @brief Interface für eine geordnete Menge.
 */
template <class T>
class Abstrac_geordnete_menge {
public:
    virtual ~Abstract_geordnete_menge() = default;

    /// Gibt die größe der Menge zurück 
    virtual size_t size() const = 0;

    /// Gibt das erste Element der Menge zurück.
    virtual T get_first() const = 0;
    
    /// Gibt den nachfolger zurück.
    virtual T next(const T&)  = 0;

    /// Gibt das letzte Element der Menge
    virtual T last_element() const = 0;

    /// Fügt ein Element in die Menge ein.
    virtual void insert(const T&) = 0;

    /// Entfernt ein Element aus der Menge.
    virtual void remove(const T&) = 0;
    
    /// Prüft ob ein Element in der Menge entahlten ist.
    virtual bool search(const T&) = 0;

    /// Gibt die Menge aus.
    virtual void print() const = 0;
};
}