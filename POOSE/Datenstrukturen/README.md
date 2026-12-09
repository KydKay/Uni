# ProjectAlpha – Stack und Queue (POOSE Praktikum SoSe 2025)

## Verantwortlichkeit

**Bearbeiter:** Nourhan El Masri
**Teilaufgabe:** Implementierung der generischen Datenstrukturen `Stack<T>` und `Queue<T>`, einschließlich:
- Abstrakter Interfaces
- Konkreter Implementierungen mit Templates
- Iteratorunterstützung
- Fehlerbehandlung
- Unit Tests mit Google Test
- Beispielprogramm zur Demonstration
- Laufzeitvergleich mit std::stack / std::queue mittels `std::chrono`

---

## Überblick

Dieses Teilprojekt enthält die Umsetzung zweier grundlegender Datenstrukturen:

- `Stack<T>` (LIFO-Prinzip)
- `Queue<T>` (FIFO-Prinzip)

Die Klassen wurden generisch mittels Templates entwickelt und basieren jeweils auf einem abstrakten Interface. Ziel war es, die Nutzung, Testbarkeit und Erweiterbarkeit gemäß den Prinzipien objektorientierter Softwareentwicklung sicherzustellen.

---

## Struktur
ProjectAlpha/
├── include/
│ └── ProjectAlpha/
│ ├── AbstractStack.hpp
│ ├── AbstractQueue.hpp
│ ├── Stack.hpp
│ └── Queue.hpp
│ ├── Stack.ipp
│ └── Queue.ipp
├── src/
│ 
├── tests/
│ ├── test_stack_queue.cpp
│ ├── test_iterator_queue.cpp
│ └── test_iterator_stack.cpp
├── examples/
│ ├── main.cpp
│ └── benchmark.cpp
├── CMakeLists.txt


---

## Funktionsumfang

- Abstrakte Interfaces für Stack und Queue
- Konkrete Realisierung auf Basis von `std::vector` (für Stack) und `std::deque` (für Queue)
- Templates für typsichere Wiederverwendbarkeit
- Fehlerbehandlung bei Zugriffen auf leere Strukturen
- Unterstützung für Iteration mittels `begin()` und `end()`
- Unit Tests mit Google Test
- Beispielprogramm zum manuellen Ausprobieren
- Laufzeitanalyse mittels `std::chrono` im Vergleich zu STL-Datenstrukturen

---

## Iterator-Unterstützung

Sowohl Stack als auch Queue wurden erweitert, um die Nutzung in C++-typischen `for`-Schleifen zu ermöglichen. Beispiel:

```cpp
Stack<int> s;
s.push(10);
s.push(20);
s.push(30);

for (int x : s) {
    std::cout << x << " ";
}
// Ausgabe: 30 20 10

Queue<std::string> q;
q.enqueue("Hallo");
q.enqueue("Welt");

for (const auto& str : q) {
    std::cout << str << " ";
}
// Ausgabe: Hallo Welt

## Laufzeitanalyse mit std::chrono

Zur Analyse des Laufzeitverhaltens wurde ein separates Benchmark-Programm erstellt. Dieses misst mithilfe von `std::chrono` die Dauer, die eigene Stack- und Queue-Implementierungen für 1.000.000 Einfügeoperationen benötigen, und vergleicht sie mit den entsprechenden Standardbibliotheken (`std::stack`, `std::queue`).

```bash
./run_benchmark
```

Beispielausgabe:

```
--- Laufzeittest Stack ---
Eigener Stack: 45 ms
std::stack:    40 ms

--- Laufzeittest Queue ---
Eigene Queue: 47 ms
std::queue:    41 ms
```

---
## Kompilierung und Ausführung
Das Projekt verwendet CMake zur Verwaltung des Build-Prozesses und lädt Google Test automatisch per FetchContent.

### Schritte:

```bash
mkdir build
cd build
cmake ..
make
ctest
./run_tests
./run_example
./run_benchmark
```
## Hinweise zur Umsetzung

- Die Iteratorfunktionen (`begin()`, `end()`) wurden nur in den konkreten Klassen (`Stack`, `Queue`) realisiert.
- Das abstrakte Interface wurde bewusst nicht erweitert, da Iteration keine zentrale Eigenschaft einer abstrakten Stack- oder Queue-Datenstruktur ist.
- Die Implementierungen wurden per `.hpp`/`.ipp` sauber voneinander getrennt.

---
