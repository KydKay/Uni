#pragma once
#include <string>
#include <vector>
#include <map>
#include <random>
#include <sstream>

namespace blackjack {

// Enumeration für die vier Kartenfarben (Symbole)
enum class Suit { Hearts, Diamonds, Clubs, Spades };

// Enumeration für Kartenwerte (2-10, Bildkarten und Ass)
enum class Rank {
    Two = 2, Three, Four, Five, Six, Seven, Eight, Nine, Ten,
    Jack, Queen, King, Ace
};

// Struktur für eine einzelne Spielkarte
struct Card {
    Suit suit;            // Farbe (Herz, Pik, etc.)
    Rank rank;            // Wert der Karte (2, ..., Bube, Dame...)
    std::string toString() const;  // Liefert eine Textdarstellung wie "10♥"
    int getValue() const;          // Liefert den numerischen Wert der Karte
};

// Klasse zur Verwaltung eines Kartenstapels (Deck)
class Deck {
public:
    Deck();               // Erstellt ein vollständiges Kartendeck (52 Karten)
    Card draw();          // Gibt die oberste Karte zurück und entfernt sie
private:
    std::vector<Card> cards;    // Alle Karten im Stapel
    std::mt19937 rng;           // Zufallsgenerator
    void shuffle();             // Mischen des Decks
};

// Klasse für einen Spieler
class Player {
public:
    Player(std::string name);  // Erstellt einen Spieler mit Namen
    Player() = default;        // Default-Konstruktor

    void addCard(Card c);      // Fügt eine Karte zur Hand hinzu
    int getScore() const;      // Berechnet die aktuelle Punktzahl
    bool isBusted() const;     // Gibt true zurück, wenn über 21 Punkte
    std::string getName() const;      // Gibt den Spielernamen zurück
    std::string handToString() const; // Textdarstellung der Kartenhand
    const Card& getFirstCard() const; // Gibt die erste Karte zurück
    int getHandSize() const;          // Gibt die Anzahl Karten zurück

    int getChips() const;              // Chips anzeigen
    void adjustChips(int amount);      // Chips anpassen
    bool removeChips(int amount);      // Chips abziehen

private:
    std::string name;
    std::vector<Card> hand;
    int chips = 100; // Startwert, z. B. 100 Chips pro Spieler
};  

// Klasse für ein komplettes Blackjack-Spiel
class Game {
public:
    void addPlayer(const std::string& name);               // Spieler hinzufügen
    void startGame();                                      // Spiel starten, Karten verteilen
    void dealerPlay();                                     // Führt den Zug des Dealers aus

    std::string playerMove(const std::string& name, const std::string& action); // Spielerzug
    std::string getState(const std::string& name) const;   // Gibt Spielstatus aus Sicht des Spielers zurück
    std::string getFullGameStatus() const;   // Zeigt kompletten Status aller Spieler & Dealer
    bool isFinished() const;                               // prüft, ob alle Spieler ihren Zug gemacht haben
    std::vector<std::string> getWinners() const;           // gibt den Gewinner zurück
    const std::map<std::string, Player>& getPlayers() const;    // gibt die Spieler zurück
    const Player& getDealer() const;                            // gibt den Dealer zurück
    int adjustPlayerChips(const std::string& name, int amount); // passt die Chips eines Spielers an

private:
    Deck deck;                                     // Kartenstapel
    std::map<std::string, Player> players;         // Spieler nach Name gespeichert
    size_t currentPlayerIndex;                     // Wer ist aktuell am Zug
    std::vector<std::string> playerOrder;          // Zugreihenfolge der Spieler
    bool gameStarted = false;                      // Statusflag: Ist das Spiel aktiv?
    Player dealer;                                 // Der Dealer, intern verwaltet
    bool dealerPlayed = false;                     // Ob der Dealer schon gespielt hat
};


}