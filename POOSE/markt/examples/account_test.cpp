#include "account.hpp"
#include <iostream>

int main() {
    Account konto(1000.0); // Start mit 1000 POOSE-Coins

    std::cout << "Startguthaben: " << konto.getBalance() << " POOSE-Coins" << std::endl;

    konto.deposit(500.0);
    std::cout << "Nach Einzahlung: " << konto.getBalance() << " POOSE-Coins" << std::endl;

    if (konto.withdraw(200.0)) {
        std::cout << "Nach Auszahlung: " << konto.getBalance() << " POOSE-Coins" << std::endl;
    } else {
        std::cout << "Auszahlung fehlgeschlagen: zu wenig Guthaben!" << std::endl;
    }

    if (!konto.withdraw(2000.0)) {
        std::cout << "Fehler: Versuchte Überziehung blockiert!" << std::endl;
    }

    return 0;
}
