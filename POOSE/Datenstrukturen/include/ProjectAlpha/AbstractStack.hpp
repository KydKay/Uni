#pragma once

namespace ProjectAlpha {

// Abstraktes Interface für Stack
template <typename T>
class AbstractStack {
public:
    virtual ~AbstractStack() = default;

    // Element oben auf den Stack legen
    virtual void push(const T& item) = 0;

    // Oberstes Element entfernen
    virtual void pop() = 0;

    // Oberstes Element lesen (ohne entfernen)
    virtual T top() const = 0;

    // Prüfen ob Stack leer ist
    virtual bool isEmpty() const = 0;
};

}
