#pragma once

#include <ProjectAlpha/List.hpp>

namespace ProjectAlpha{

/**
 * @brief Interface für die hashende Menge
 */

template<class T>
class Abstract_Hashende_Menge{
public:

    /// Destruktor für hashende Menge
    virtual ~Abstract_Hashende_Menge() = default;

    /// Gibt die größe der Menge zurück
    virtual size_t size() = 0;
    
    /// Gibt ein Element der Menge zurück
    virtual ListNodePtr<T> get(const T& x) = 0;

    ///prüft ob ein Element bereits in der Liste ist
    virtual bool contains(const T& x) = 0;

    /// Fügt ein Element in der Menge ein
    virtual void insert(const T& x) = 0;

    /// Entfernt eine Element aus der menge
    virtual void remove(const T& x) = 0;

    /// Druckt die Menge
    virtual void print() = 0;

    /// Verändert die größe der Menge
    virtual void rehash(size_t new_num_buckets) = 0;
};
}