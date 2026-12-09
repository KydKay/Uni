<<<<<<< Readme.md

### Amelie Lorenzen
Festhalten der Planung durch UML - - 
Implementierung der generischen Datentypen PriorityQueue<T> und DoublyLinkedList<T>

### Die Implementierung beinhaltet Folgendes:
Abstrakte Interfaces - 
Implementierung realisierender Klassen - 
Iterierbarkeit der Klassen - 
Vererbungshierarchie der Listen - 
Ausnahmebehandlungen - 
Demos zum Demonstrieren der Funktionen - 
Unit Tests (Google Test) zum Überprüfen der Funktionalität - 
Laufzeitvergleich der PriorityQueue mit der der STL mithilfe std::chrono -> dazu Erstellung eines Benchmark-Programmes mit den Testgrößen 100, 500, 1000, 5000, 10000, 50000, 100000, 250000, 500000 und 1000000 und jeweils 5 Durchläufen


Die Projektstruktur ist folgendermaßen aufgebaut:

### Struktur:
├── include/
│ └── ProjectAlpha/
│ ├── (AbstractList.hpp)
│ ├── AbstractDoublyLinkedList.hpp
│ ├── AbstractPriorityQueue.hpp
│ ├── (List.hpp)
│ ├── (List.ipp)
│ ├── (ListNode.hpp)
│ ├── (ListNode.ipp)
│ ├── DoublyLinkedNode.hpp
│ ├── DoublyLinkedNode.ipp
│ ├── DoublyLinkedList.hpp
│ ├── DoublyLinkedList.ipp
│ ├── PriorityQueue.hpp
│ └── PriorityQueue.ipp
├── src/
│ ├── (List.cpp)
│ ├── DoublyLinkedList.cpp
│ └── PriorityQueue.cpp
├── tests/
│ ├── (demo_list_test.cpp)
│ ├── demo_doublylinkedlist_test.cpp
│ └── demo_priorityqueue_test.cpp
├── examples/
│ ├── (demo_list.cpp)
│ ├── demo_doublylinkedlist.cpp
│ └── demo_priorityqueue.cpp
├── CMakeLists.txt


### Projekt bauen
Um das Projekt zu bauen wird dieser Befehl verwendet:
```
mkdir build
cd build
cmake ..
make
```

# ProjectAlpha – Einfach verkettete Liste, Hashende Menge und geordnete menge (POOSE Praktikum SoSe 2025)

## Verantwortlichkeit

**Bearbeiter:** Kian Shams Masjedi
**Teilaufgabe:** Implementierung der generischen Datenstrukturen `List<T>` und `Hashende_menge<T>`, einschließlich:
- Abstrakter Interfaces
- Konkreter Implementierungen mit Templates
- Iteratorunterstützung
- Fehlerbehandlung
- Unit Tests mit Google Test
- Beispielprogramm zur Demonstration
- Interface für die geordnete Menge
- Implementierung der Daten Struktur des ListNodePtr

---

## Überblick

Dieses Teilprojekt enthält die Umsetzung zweier grundlegender Datenstrukturen:

- `List<T>` 
- `Hashende_menge<T>`

Die Klassen wurden generisch mittels Templates entwickelt und basieren jeweils auf einem abstrakten Interface. Ziel war es, die Nutzung, Testbarkeit und Erweiterbarkeit gemäß den Prinzipien objektorientierter Softwareentwicklung sicherzustellen.

---

## Struktur
ProjectAlpha/
├── include/
│ └── ProjectAlpha/
│ ├── Abstract_geordnete_menge.hpp
│ ├── Abstract_hashende_menge.hpp
│ ├── AbstractList.hpp
│ ├── Hashende_menge.hpp
│ ├── Hashende_menge.ipp
│ ├── List.hpp
│ ├── List.ipp
│ ├── ListNode.hpp
│ └── ListNode.ipp
├── src/
│ ├── Hashende_menge.ipp
│ └── List.ipp
├── tests/
│ ├── demo_hashende_menge_test.cpp
│ └── demo_list_test.cpp
├── examples/
│ ├── menge_demo.cpp
│ └── list_demo.cpp
├── CMakeLists.txt


---

## Funktionsumfang

- Abstrakte Interfaces für Stack und Queue
- Konkrete Realisierung auf Basis von `std::vector` (für Hashende Menge)
- Templates für typsichere Wiederverwendbarkeit
- Fehlerbehandlung bei Zugriffen auf leere Strukturen
- Unterstützung für Iteration mittels `begin()` und `end()`
- Unit Tests mit Google Test
- Beispielprogramm zum manuellen Ausprobieren

---
>>>>>>> Readme.md
