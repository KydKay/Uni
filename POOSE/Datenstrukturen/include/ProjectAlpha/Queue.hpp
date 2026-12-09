#pragma once
#include "AbstractQueue.hpp"
#include <deque>
#include <stdexcept>

namespace ProjectAlpha {

// Konkrete Implementierung einer Queue mit std::deque
// Diese Version ist iterierbar mit begin() / end()
template <typename T>
class Queue : public AbstractQueue<T> {
private:
    std::deque<T> data;  // Direkt verwendbarer Container

public:
    // Element hinten anhängen
    void enqueue(const T& item) override;

    // Element vorne entfernen
    void dequeue() override;

    // Erstes Element lesen
    T front() const override;

    // Prüfen ob leer
    bool isEmpty() const override;

    // Iterator-Unterstützung
    using iterator = typename std::deque<T>::iterator;
    using const_iterator = typename std::deque<T>::const_iterator;

    iterator begin() { return data.begin(); }
    iterator end() { return data.end(); }

    const_iterator begin() const { return data.begin(); }
    const_iterator end() const { return data.end(); }
};

} // namespace ProjectAlpha

#include <ProjectAlpha/Queue.ipp>
