#include "ProjectAlpha/Stack.hpp"
#include "ProjectAlpha/Queue.hpp"
#include <iostream>
#include <string>

using namespace ProjectAlpha;

int main() {
    std::cout << "Stack Beispiel:\n";
    Stack<int> intStack;
    intStack.push(10);
    intStack.push(20);
    std::cout << "Top: " << intStack.top() << "\n";
    intStack.pop();
    std::cout << "Top nach pop: " << intStack.top() << "\n\n";

    Stack<int> s;
s.push(1); s.push(2); s.push(3);

std::cout << "Iteriere Stack (von oben nach unten):\n";
for (int x : s) {
    std::cout << x << " ";
}


    std::cout << "Queue Beispiel:\n";
    Queue<std::string> stringQueue;
    stringQueue.enqueue("Hallo");
    stringQueue.enqueue("Welt");
    std::cout << "Front: " << stringQueue.front() << "\n";
    stringQueue.dequeue();
    std::cout << "Front nach dequeue: " << stringQueue.front() << "\n";

std::cout << "Queue Beispiel:\n";
Queue<std::string> q;
q.enqueue("Hallo");
q.enqueue("Welt");

std::cout << "Front: " << q.front() << "\n";
q.dequeue();
std::cout << "Front nach dequeue: " << q.front() << "\n";

std::cout << "Iteriere Queue:\n";
for (const std::string& str : q) {
    std::cout << str << " ";  // Sollte: Welt
}

    return 0;
}
