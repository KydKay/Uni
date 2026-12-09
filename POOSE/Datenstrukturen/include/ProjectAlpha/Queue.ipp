#pragma once

template <typename T>
void ProjectAlpha::Queue<T>::enqueue(const T& item) {
    data.push_back(item);  // ans Ende anhängen
}

template <typename T>
void ProjectAlpha::Queue<T>::dequeue() {
    if (data.empty()) throw std::out_of_range("Queue ist leer");
    data.pop_front();  // erstes Element entfernen
}

template <typename T>
T ProjectAlpha::Queue<T>::front() const {
    if (data.empty()) throw std::out_of_range("Queue ist leer");
    return data.front();
}

template <typename T>
bool ProjectAlpha::Queue<T>::isEmpty() const {
    return data.empty();
}
