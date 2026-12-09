#include "user.hpp"
#include "item.hpp"
#include <iostream>

int main() {
    User user("Max", "password123", 1000.0);

    std::cout << "Benutzername: " << user.getUsername() << std::endl;
    std::cout << "Kontostand: " << user.getAccount().getBalance() << std::endl;

    // Erstelle ein Item (jetzt mit drift & volatility!)
    Item ps5(1, "PlayStation 5", 499.99, 0.01, 0.05);

    user.addItem(ps5);

    std::cout << "Items im Inventar: " << user.getInventory().size() << std::endl;
    for (const auto& item : user.getInventory()) {
        std::cout << "- " << item.getName()
                  << " (" << item.getValue() << " POOSE-Coins)" << std::endl;
    }

    return 0;
}
