// Datei: examples/demo.cpp

#include "BlackJack/BlackJack.hpp"
#include <iostream>

using namespace blackjack;

int main() {
    Game spiel;

    // Spieler hinzufügen
    spiel.addPlayer("Anna");
    spiel.addPlayer("Tessa");
    spiel.addPlayer("Dealer"); // Dealer ist ebenfalls ein Spieler

    // Spiel starten
    spiel.startGame();

    // Status vor dem Zug von Anna
    std::cout << "[Anna Status – vor dem Zug]\n";
    std::cout << spiel.getState("Anna") << "\n";

    // Anna zieht eine Karte
    std::cout << "[Anna Aktion: hit]\n";
    std::cout << spiel.playerMove("Anna", "hit") << "\n";

    // Status nach dem Zug von Anna
    std::cout << "[Anna Status – nach dem Zug]\n";
    std::cout << spiel.getState("Anna") << "\n";

    // Status vor dem Zug von Tessa
    std::cout << "[Tessa Status – vor dem Zug]\n";
    std::cout << spiel.getState("Tessa") << "\n";

    // Tessa passt
    std::cout << "[Tessa Aktion: stand]\n";
    std::cout << spiel.playerMove("Tessa", "stand") << "\n";

    // Status nach dem Zug von Tessa
    std::cout << "[Tessa Status – nach dem Zug]\n";
    std::cout << spiel.getState("Tessa") << "\n";

    // Dealer spielt automatisch
    spiel.dealerPlay();

    // Gesamtstatus ausgeben
    std::cout << "\n--- Gesamtstatus ---\n";
    std::cout << spiel.getFullGameStatus();

    return 0;
}
