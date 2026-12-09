#include "BlackJack/BlackJack.hpp"
#include <algorithm>
#include <stdexcept>
#include <iostream>

namespace blackjack {

// ============================
// ======== Klasse Card =======
// ============================

// Gibt eine lesbare Darstellung der Karte zurück (z. B. "10♥", "K♠", "A♦")
std::string Card::toString() const {
    const std::string suits[] = {"♥", "♦", "♣", "♠"};  // Zeichen für Farben
    const std::string ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};  // Kartenwerte als Strings
    int r = static_cast<int>(rank);  // Cast zum numerischen Wert
    std::string rankStr = (r <= 10) ? std::to_string(r) : ranks[r - 2];  // Konvertierung in passenden String
    return rankStr + suits[static_cast<int>(suit)];
}

// Gibt den numerischen Wert der Karte zurück (Ass = 11, Bilder = 10, Rest = Zahlenwert)
int Card::getValue() const {
    switch (rank) {
        case Rank::Jack:
        case Rank::Queen:
        case Rank::King:
            return 10;  // Bildkarten zählen 10
        case Rank::Ace:
            return 11;  // Ass zählt zunächst 11
        default:
            return static_cast<int>(rank);  // Zahlenkarten behalten ihren Wert
    }
}

// ============================
// ======== Klasse Deck =======
// ============================

// Konstruktor: Erzeugt ein vollständiges 52-Karten-Deck und mischt es
Deck::Deck() {
    for (int s = 0; s < 4; ++s) {          // Für jede der vier Farben
        for (int r = 2; r <= 14; ++r) {    // Kartenwerte 2 bis Ass
            Rank rank = (r <= 10) ? static_cast<Rank>(r) : static_cast<Rank>(10);
            if (r == 11) rank = Rank::Jack;
            else if (r == 12) rank = Rank::Queen;
            else if (r == 13) rank = Rank::King;
            else if (r == 14) rank = Rank::Ace;
            cards.push_back(Card{static_cast<Suit>(s), rank});
        }
    }
    rng.seed(std::random_device{}());  // Zufallszahlengenerator initialisieren
    shuffle();  // Deck mischen
}

// Mischt das Kartendeck zufällig durch
void Deck::shuffle() {
    std::shuffle(cards.begin(), cards.end(), rng);
}

// Zieht die oberste Karte vom Deck (LIFO)
Card Deck::draw() {
    if (cards.empty()) throw std::runtime_error("Deck ist leer");
    Card c = cards.back();  // letzte Karte
    cards.pop_back();       // Karte entfernen
    return c;
}

// ==============================
// ======== Klasse Player =======
// ==============================

// Konstruktor: Setzt den Namen des Spielers
Player::Player(std::string name) : name(std::move(name)) {}

// Fügt der Hand des Spielers eine Karte hinzu
void Player::addCard(Card c) {
    hand.push_back(c);
}

// Berechnet den Punktestand der Hand unter Berücksichtigung von Assen
int Player::getScore() const {
    int total = 0, aces = 0;
    for (auto& c : hand) {
        int v = c.getValue();
        if (v == 11) ++aces;  // Ass gefunden
        total += v;
    }
    // Reduziere Ass-Wert auf 1, wenn Gesamtwert > 21
    while (total > 21 && aces--) total -= 10;
    return total;
}

// Prüft, ob Spieler mehr als 21 Punkte hat (verloren)
bool Player::isBusted() const {
    return getScore() > 21;
}

// Gibt den Namen des Spielers zurück
std::string Player::getName() const {
    return name;
}

// Gibt alle Karten des Spielers als String zurück
std::string Player::handToString() const {
    std::ostringstream oss;
    for (auto& c : hand) oss << c.toString() << " ";
    return oss.str();
}

// Gibt die erste Karte (für verdeckte Dealerkarte)
const Card& Player::getFirstCard() const {
    return hand.at(0);
}

// Anzahl der Karten in der Hand
int Player::getHandSize() const {
    return static_cast<int>(hand.size());
}

// Aktueller Chipstand des Spielers
int Player::getChips() const {
    return chips;
}

// Erhöht oder verringert den Chipstand (z. B. bei Gewinn/Verlust)
void Player::adjustChips(int amount) {
    chips += amount;
}

// Versucht, Chips abzuziehen – Rückgabe ob genug Chips da waren
bool Player::removeChips(int amount) {
    if (chips >= amount) {
        chips -= amount;
        return true;
    }
    return false;
}

// =============================
// ======== Klasse Game ========
// =============================

// Fügt einen neuen Spieler hinzu (wenn das Spiel noch nicht gestartet ist)
void Game::addPlayer(const std::string& name) {
    if (gameStarted) throw std::runtime_error("Spiel läuft bereits");
    Player newPlayer(name);
    players[name] = newPlayer;
    playerOrder.push_back(name);
}

// Startet das Spiel und teilt jedem Spieler zwei Karten aus
void Game::startGame() {
    if (players.empty()) throw std::runtime_error("Mindestens ein Spieler nötig");
    for (auto& [name, player] : players) {
        player.addCard(deck.draw());
        player.addCard(deck.draw());
    }
    dealer = Player("Dealer");
    dealer.addCard(deck.draw());
    dealer.addCard(deck.draw());
    currentPlayerIndex = 0;
    gameStarted = true;
    dealerPlayed = false;
}


// Verarbeitet den Spielzug eines Spielers (hit = Karte ziehen, stand = passen)
std::string Game::playerMove(const std::string& name, const std::string& action) {
    if (!gameStarted) return "Spiel wurde noch nicht gestartet.";
    if (playerOrder[currentPlayerIndex] != name) return "Du bist nicht am Zug.";

    Player& p = players[name];
    if (action == "hit") {
        p.addCard(deck.draw());
        if (p.isBusted()) {
            ++currentPlayerIndex;
            return name + " hat überzogen mit " + std::to_string(p.getScore()) + " Punkten.";
        }
        return name + " nimmt eine Karte. Neuer Punktestand: " + std::to_string(p.getScore());
    } else if (action == "stand") {
        ++currentPlayerIndex;
        return name + " passt.";
    } else {
        return "Ungültige Aktion.";
    }
}

// Gibt den aktuellen Zustand des Spiels aus Sicht eines Spielers zurück
std::string Game::getState(const std::string& name) const {
    std::ostringstream oss;

    auto it = players.find(name);
    if (it == players.end())
        return "Spieler nicht gefunden.\n";

    const auto& p = it->second;
    oss << "Deine Karten: " << p.handToString() << "\n";
    oss << "Punktestand: " << p.getScore() << "\n";
    oss << "Chips: " << p.getChips() << "\n";

    // Zugstatus absichern
    if (currentPlayerIndex < playerOrder.size()) {
        const std::string& current = playerOrder.at(currentPlayerIndex);
        if (current == name)
            oss << "Du bist am Zug.\n";
        else
            oss << "Warte auf: " << current << "\n";
    } else {
        oss << "Kein Spieler ist mehr am Zug.\n";
    }

    return oss.str();
}



// Führt den Zug des Dealers durch und bewertet anschließend alle Spieler
void Game::dealerPlay() {
    while (dealer.getScore() < 17) {
        dealer.addCard(deck.draw());
    }

    int dealerScore = dealer.getScore();
    bool dealerBust = dealer.isBusted();

    std::stringstream result;
    result << "\n--- Spiel beendet ---\n";
    result << "Dealer (" << dealer.handToString() << ") → " << dealerScore << "\n";

    for (auto& [name, player] : players) {
        int playerScore = player.getScore();
        result << name << " (" << player.handToString() << ") → " << playerScore << " → ";

        if (player.isBusted()) {
            result << "Verloren (über 21)\n";
            player.adjustChips(-10);
        } else if (dealerBust) {
            result << "Gewonnen (Dealer über 21)\n";
            player.adjustChips(10);
        } else if (playerScore > dealerScore) {
            result << "Gewonnen\n";
            player.adjustChips(10);
        } else if (playerScore < dealerScore) {
            result << "Verloren\n";
            player.adjustChips(-10);
        } else {
            result << "Unentschieden\n";
        }

        result << "Chips jetzt: " << player.getChips() << "\n";
    }

    std::cout << result.str();  // Ausgabe auf Konsole
    gameStarted = false;
    dealerPlayed = true;
}

// Gibt den vollständigen Spielstatus (alle Spieler + Dealer) als Text aus
std::string Game::getFullGameStatus() const {
    std::ostringstream oss;

    if (!gameStarted) {
        oss << "Spiel wurde noch nicht gestartet.\n";
        return oss.str();
    }

    // Spielerstatus anzeigen
    for (const auto& name : playerOrder) {
        const Player& p = players.at(name);
        oss << "[" << name << " Status]\n";
        oss << "Karten: " << p.handToString() << "\n";
        oss << "Punkte: " << p.getScore() << "\n";
        oss << "Chips: " << p.getChips() << "\n";
        if (playerOrder[currentPlayerIndex] == name)
            oss << "→ Am Zug\n";
        else
            oss << "→ Wartet\n";
        oss << "\n";
    }

    // Dealerstatus anzeigen
    oss << "[Dealer Status]\n";
    if (!dealerPlayed) {
        if (dealer.getHandSize() >= 1) {
            oss << "Karten: " << dealer.getFirstCard().toString() << " [?]\n";
            oss << "Punkte: ?\n";
        } else {
            oss << "Karten: (leer)\n";
            oss << "Punkte: 0\n";
        }
    } else {
        oss << "Karten: " << dealer.handToString() << "\n";
        oss << "Punkte: " << dealer.getScore() << "\n";
    }

    return oss.str();
}


// Gibt zurück, ob alle Spieler fertig sind
bool Game::isFinished() const {
    return currentPlayerIndex >= playerOrder.size();
}


// Gibt alle Spieler zurück, die gegen den Dealer gewonnen haben
std::vector<std::string> Game::getWinners() const {
    std::vector<std::string> winners;
    if (!dealerPlayed) return winners;

    int dealerScore = dealer.getScore();
    for (const auto& [name, player] : players) {
        if (!player.isBusted() &&
            (dealer.isBusted() || player.getScore() > dealerScore)) {
            winners.push_back(name);
        }
    }
    return winners;
}

// gibt die Spieler zurück
const std::map<std::string, Player>& Game::getPlayers() const {
    return players;
}

// gibt den Dealer zurück
const Player& Game::getDealer() const {
    return dealer;
}


// passt Chips für einen Spieler an
int Game::adjustPlayerChips(const std::string& name, int amount) {
    auto it = players.find(name);
    if (it == players.end()) throw std::runtime_error("Spieler nicht gefunden");
    it->second.adjustChips(amount);
    return it->second.getChips();
}



}

