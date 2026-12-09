#include "ProjectAlpha/Stack.hpp"
#include "ProjectAlpha/Queue.hpp"
#include <iostream>
#include <chrono>
#include <stack>
#include <queue>

using namespace ProjectAlpha;

// Funktion zur Messung der Zeit für Push-Operationen auf Stack
void benchmark_stack() {
    const int n = 1000000; // Anzahl der Elemente, die eingefügt werden

    // Eigener Stack
    Stack<int> myStack;
    auto start1 = std::chrono::high_resolution_clock::now(); // Startzeit messen
    for (int i = 0; i < n; ++i) {
        myStack.push(i); // Element auf Stack legen
    }
    auto end1 = std::chrono::high_resolution_clock::now(); // Endzeit messen
    auto duration1 = std::chrono::duration_cast<std::chrono::milliseconds>(end1 - start1).count();
    std::cout << "Eigener Stack: " << duration1 << " ms" << std::endl;

    // Vergleich mit std::stack
    std::stack<int> stdStack;
    auto start2 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < n; ++i) {
        stdStack.push(i);
    }
    auto end2 = std::chrono::high_resolution_clock::now();
    auto duration2 = std::chrono::duration_cast<std::chrono::milliseconds>(end2 - start2).count();
    std::cout << "std::stack:    " << duration2 << " ms" << std::endl;
}

// Funktion zur Messung der Zeit für Enqueue-Operationen auf Queue
void benchmark_queue() {
    const int n = 1000000; // Anzahl der Elemente, die eingefügt werden

    // Eigene Queue
    Queue<int> myQueue;
    auto start1 = std::chrono::high_resolution_clock::now(); // Startzeit messen
    for (int i = 0; i < n; ++i) {
        myQueue.enqueue(i); // Element hinten anhängen
    }
    auto end1 = std::chrono::high_resolution_clock::now(); // Endzeit messen
    auto duration1 = std::chrono::duration_cast<std::chrono::milliseconds>(end1 - start1).count();
    std::cout << "Eigene Queue: " << duration1 << " ms" << std::endl;

    // Vergleich mit std::queue
    std::queue<int> stdQueue;
    auto start2 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < n; ++i) {
        stdQueue.push(i); // std::queue verwendet push()
    }
    auto end2 = std::chrono::high_resolution_clock::now();
    auto duration2 = std::chrono::duration_cast<std::chrono::milliseconds>(end2 - start2).count();
    std::cout << "std::queue:    " << duration2 << " ms" << std::endl;
}

int main() {
    // Test für Stack-Datenstruktur
    std::cout << "--- Laufzeittest Stack ---" << std::endl;
    benchmark_stack();

    // Test für Queue-Datenstruktur
    std::cout << "\n--- Laufzeittest Queue ---" << std::endl;
    benchmark_queue();

    return 0;
}
