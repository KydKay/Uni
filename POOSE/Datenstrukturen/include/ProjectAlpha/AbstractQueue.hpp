#pragma once

namespace ProjectAlpha {

// Abstraktes Interface für Queue
template <typename T>
class AbstractQueue {
public:
    virtual ~AbstractQueue() = default;

    // Element am Ende einfügen
    virtual void enqueue(const T& item) = 0;

    // Erstes Element entfernen
    virtual void dequeue() = 0;

    // Erstes Element lesen (ohne entfernen)
    virtual T front() const = 0;

    // Prüfen ob Queue leer ist
    virtual bool isEmpty() const = 0;
};

}
