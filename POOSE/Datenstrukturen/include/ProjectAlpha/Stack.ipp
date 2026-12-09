#pragma once

// Fügt ein Element oben auf den Stack
template <typename T>
void ProjectAlpha::Stack<T>::push(const T& item) {
    data.push_back(item);  // std::vector fügt hinten ein → entspricht oben beim Stack
}

// Entfernt das oberste Element vom Stack
template <typename T>
void ProjectAlpha::Stack<T>::pop() {
    // Falls der Stack leer ist, wird eine Ausnahme geworfen
    if (data.empty()) throw std::out_of_range("Stack ist leer");

    data.pop_back();  // Entfernt das letzte Element → entspricht "oben"
}

// Gibt das oberste Element zurück, ohne es zu entfernen
template <typename T>
T ProjectAlpha::Stack<T>::top() const {
    // Wenn leer → Fehler
    if (data.empty()) throw std::out_of_range("Stack ist leer");

    return data.back();  // Gibt letztes Element zurück
}

// Prüft, ob der Stack leer ist
template <typename T>
bool ProjectAlpha::Stack<T>::isEmpty() const {
    return data.empty();  // true → leer, false → enthält Elemente
}
