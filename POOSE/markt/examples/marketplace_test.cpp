#include "marketplace.hpp"
#include <iostream>

int main() {
    Marketplace market;

    // 1. Zwei Nutzer mit Startguthaben
    User max("Max", "passwortMax", 1000.0);
    User lena("Lena", "passwortLena", 500.0);

    // 2. Item: PS5 mit Drift & Volatility!
    Item ps5(1, "PlayStation 5", 499.99, 0.01, 0.05);

    // 3. Lena hat PS5
    lena.addItem(ps5);

    // 4. Marketplace registrieren
    market.registerUser(max);
    market.registerUser(lena);
    market.addItem(ps5);

    // 5. Handel
    bool success = market.trade("Max", "Lena", 1, 499.99);

    std::cout << "Handel erfolgreich? " << (success ? "ja" : "nein") << std::endl;

    if (success) {
        std::cout << "Max' Guthaben: " << market.getUser("Max")->getAccount().getBalance() << " POOSE-Coins" << std::endl;
        std::cout << "Lenas Guthaben: " << market.getUser("Lena")->getAccount().getBalance() << " POOSE-Coins" << std::endl;

        std::cout << "Max' Items: ";
        for (const auto& item : market.getUser("Max")->getInventory()) {
            std::cout << item.getName() << " ";
        }
        std::cout << std::endl;

        std::cout << "Lenas Items: " << market.getUser("Lena")->getInventory().size() << std::endl;
    }

    return 0;
}
