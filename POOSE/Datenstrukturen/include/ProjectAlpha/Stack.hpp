#pragma once

// Einbindung des Interfaces für Stack
#include "AbstractStack.hpp"
#include <vector>
#include <stdexcept>

namespace ProjectAlpha {  // Unser Projekt-Namespace

// Konkrete Implementierung eines generischen Stacks
// Der Stack speichert Elemente vom Typ T und verwendet std::vector intern
template <typename T>
class Stack : public AbstractStack<T> {
private:
    std::vector<T> data;  // Vektor als Speicher für Stack-Daten (LIFO-Prinzip)

public:
    // Legt ein Element oben auf den Stack
    void push(const T& item) override;

    // Entfernt das oberste Element vom Stack
    void pop() override;

    // Gibt das oberste Element zurück (ohne es zu entfernen)
    T top() const override;

    // Gibt true zurück, wenn der Stack leer ist
    bool isEmpty() const override;

    //Iterator-Unterstützung
    typename std::vector<T>::const_reverse_iterator begin() const { return data.rbegin(); }
    typename std::vector<T>::const_reverse_iterator end() const { return data.rend(); }

};

}  

// Einbindung der Implementierungsdatei (.ipp mit Templates)
#include <ProjectAlpha/Stack.ipp>
