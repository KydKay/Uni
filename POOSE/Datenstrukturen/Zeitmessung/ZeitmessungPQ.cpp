#include <iostream>
#include <fstream>
#include <queue>
#include <vector>
#include <chrono>
#include <random>
#include <string>
#include "include/ProjectAlpha/MaxHeapPriorityQueue.hpp"

using namespace ProjectAlpha;

// Funktion zur Messung der Ausführungszeit einer beliebigen Funktion in Mikrosekunden
template<typename Func>
long long measure_time(Func f) {
    auto start = std::chrono::high_resolution_clock::now();  // Startzeit erfassen
    f();                                                     // Funktion ausführen
    auto end = std::chrono::high_resolution_clock::now();    // Endzeit erfassen
    // Differenz berechnen und in Mikrosekunden zurückgeben
    return std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
}


int main() {
    // Definition der verschiedenen Eingabegrößen, für die getestet wird
    std::vector<int> testSizes = {100, 500, 1000, 5000, 10000, 50000, 100000};
    int repeats = 5;  // Anzahl der Wiederholungen pro Testfall zur Mittelwertbildung

    // Öffnen einer CSV-Datei zur Ausgabe der Benchmark-Ergebnisse
    std::ofstream csv("benchmark_results.csv");
    csv << "Implementation,Operation,TestSize,Run,TimeMicroseconds\n";  // Header schreiben

    // Zufallszahlengeneratoren für die Erstellung der Testdaten
    std::random_device rd;
    std::mt19937 gen(rd());  // Zufallszahlengenerator 
    std::uniform_int_distribution<> valDist(1, 10000);  // Wertebereich für die gespeicherten Werte der Elemente der Queue
    std::uniform_int_distribution<> priDist(1, 100);    // Wertebereich für die Prioritäten der Elemente der Queue

    // Hauptschleife: durchlaufe alle Testgrößen
    for (int n : testSizes) {
        // Erzeuge zufällige Testdaten: Vektor von (Wert, Priorität)-Paaren
        std::vector<std::pair<int, int>> testData(n);
        for (int i = 0; i < n; ++i)
            testData[i] = {valDist(gen), priDist(gen)};

        // Wiederhole jeden Test mehrmals (5-mal) für zuverlässigere Ergebnisse    
        for (int run = 1; run <= repeats; ++run) {
            
            // ===== Eigene PQ =====

            // Insert-Test: Einfügen aller Elemente
            {
                long long t = measure_time([&]() {
                    MaxHeapPriorityQueue<int> pq;
                    for (auto& [v, p] : testData) pq.insert(v, p);
                });
                csv << "Eigen,Insert," << n << "," << run << "," << t << "\n";
            }

            // First-Test: Maximum abfragen, ohne zu löschen
            // Wiederhole den Aufruf mehrfach, um messbare Zeit zu bekommen
            {
                MaxHeapPriorityQueue<int> pq;
                for (auto& [v, p] : testData) pq.insert(v, p);

                long long t = measure_time([&]() {
                    volatile int x;
                    for (int i = 0; i < 100000; ++i)
                        x = pq.firstElement();  // Element mit höchster Priorität abfragen
                });
                csv << "Eigen,First," << n << "," << run << "," << t << "\n";
            }

            // Pop-Test: Alle Elemente nacheinander entfernen
            {
                MaxHeapPriorityQueue<int> pq;
                for (auto& [v, p] : testData) pq.insert(v, p);

                long long t = measure_time([&]() {
                    while (pq.size() > 0) pq.pop_max();  // Element mit höchster Priorität entfernen
                });
                csv << "Eigen,Pop," << n << "," << run << "," << t << "\n";
            }

            // Size-Test: Größe der Queue abfragen
            // Wiederhole den Aufruf mehrfach, um messbare Zeit zu bekommen
            {
                MaxHeapPriorityQueue<int> pq;
                for (auto& [v, p] : testData) pq.insert(v, p);

                long long t = measure_time([&]() {
                    volatile std::size_t x;
                    for (int i = 0; i < 100000; ++i)
                        x = pq.size();  // Aktuelle Anzahl an Elementen abfragen
                });
                csv << "Eigen,Size," << n << "," << run << "," << t << "\n";
            }

            // ===== STL PQ =====

            // Insert-Test: Alle Paare als (Priorität, Wert) einfügen
            {
                long long t = measure_time([&]() {
                    std::priority_queue<std::pair<int, int>> pq;
                    for (auto& [v, p] : testData) pq.push({p, v});
                });
                csv << "STL,Insert," << n << "," << run << "," << t << "\n";
            }

            // First-Test: Maximum abfragen, ohne zu löschen
            // Auch hier: mehrfaches Abfragen zur Messbarkeit
            {
                std::priority_queue<std::pair<int, int>> pq;
                for (auto& [v, p] : testData) pq.push({p, v});

                long long t = measure_time([&]() {
                    volatile int x;
                    for (int i = 0; i < 100000; ++i)
                        x = pq.top().second;  // Element mit höchster Priorität abfragen
                });
                csv << "STL,First," << n << "," << run << "," << t << "\n";
            }

            // Pop-Test: Alle Elemente entfernen
            {
                std::priority_queue<std::pair<int, int>> pq;
                for (auto& [v, p] : testData) pq.push({p, v});

                long long t = measure_time([&]() {
                    while (!pq.empty()) pq.pop();  // Element mit höchster Priorität entfernen
                });
                csv << "STL,Pop," << n << "," << run << "," << t << "\n";
            }

            // Size-Test: Größe abfragen
            // Mehrfachwiederholung auch hier
            {
                std::priority_queue<std::pair<int, int>> pq;
                for (auto& [v, p] : testData) pq.push({p, v});

                long long t = measure_time([&]() {
                    volatile std::size_t x;
                    for (int i = 0; i < 100000; ++i)
                        x = pq.size();  // Anzahl der Elemente abfragen
                });
                csv << "STL,Size," << n << "," << run << "," << t << "\n";
            }
        }
    }

    // Nach allen Tests: Datei schließen und Abschlussmeldung
    csv.close();
    std::cout << "Benchmark abgeschlossen. Ergebnisse in benchmark_results.csv.\n";
    return 0;
}
