#pragma once

#include <ProjectAlpha/DoublyLinkedNode.hpp>

namespace ProjectAlpha {


// Konstruktor der Klasse DoublyLinkedNode
// Dieser Konstruktor wird verwendet, um einen neuen Knoten mit den entsprechenden Daten zu initialisieren.   
template <typename T>
DoublyLinkedNode<T>::DoublyLinkedNode(T data) : _data(data) {}

// data wird mit dem übergebenen Wert 'data' initialisiert
// 'next' und 'prev' werden automatisch mit nullptr gesetzt, weil sie Standardwerte sind
// (standardmäßig wird 'next' als std::shared_ptr mit nullptr und 'prev' als std::weak_ptr mit nullptr erstellt).
 // _data speichert den Wert des Knotens (das eigentliche Nutzdatenobjekt).

}
