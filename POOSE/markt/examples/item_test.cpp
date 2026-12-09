#include "item.hpp"
#include <iostream>

int main() {
    // PlayStation mit Startwert, Drift & Volatility
    Item playstation(1, "PlayStation 5", 499.99, 0.01, 0.05);

    std::cout << "Item: " << playstation.getName() << std::endl;
    std::cout << "Startwert: " << playstation.getValue() << " POOSE-Coins" << std::endl;

    std::cout << "Drift: " << playstation.getDrift() << std::endl;
    std::cout << "Volatility: " << playstation.getVolatility() << std::endl;

    for (int i = 0; i < 5; ++i) {
        playstation.updateValue(0.001);  // nur noch dt!
        std::cout << "Wert nach Schritt " << i+1 << ": "
                  << playstation.getValue() << std::endl;
    }

    return 0;
}
