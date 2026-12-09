# BlackJack (Game cpp)
bearbeitet von Nourhan El Masri


Ziel war es, das Spiel vollständig in C++ zu modellieren und eine einfache Spiel-Logik aufzubauen, die später mit Python (über pybind11) verbunden werden kann.

## Projektstruktur

blackjack/
├── include/BlackJack/BlackJack.hpp  # Alle Klassen-Deklarationen
├── src/BlackJack.cpp                # Die gesamte Spiel-Logik
├── examples/demo.cpp                # Ein kleines Demoprogramm zum Testen
├── CMakeLists.txt                   # Projektkonfiguration

## Was wurde umgesetzt?
Card – Einzelne Spielkarte
Deck – 52 Karten, gemischt
Player – Hand, Punkte, Busted-Logik
Game – Spielerverwaltung, Zugkontrolle, Spielstatus
demo.cpp – Testbares Hauptprogramm

## Demo-Funktion
Das Programm startet ein BlackJack-Spiel mit zwei Spielern (Anna und Tessa), verteilt Karten und simuliert einfache Züge:

cpp
Copy
Edit
game.addPlayer("Anna");
game.addPlayer("Tessa");
game.startGame();

game.playerMove("Anna", "hit");
game.playerMove("Tessa", "stand");


##  Kompilieren
cd blackjack
mkdir build
cd build
cmake ..
make






# Server 
bearbeitet von Amelie Lorenzen

## Anforderungen an den Server
REST-Schnittstelle:
- 2.1: Ein REST-Endpunkt /lobby/create erstellt eine neue Spielinstanz.
- 2.2: Ein REST-Endpunkt /lobby/join lässt Spieler einer Lobby beitreten.
- 2.3: Endpunkte /game/start, /game/action, /game/status steuern den Spielverlauf.
- 2.4: Der Status-Endpunkt gibt den Spielzustand zurück (z. B. Karten, Punkte, Spielerstatus).
- 2.5: Die Endpunkte sind dokumentiert (inkl. Parameter & Beispielantworten).
- 2.6: Mehrere Lobbys/Spielinstanzen sind parallel möglich.

## Server starten
(mkdir build
cd build
cmake ..
make
cd ..)
cd server
python3 -m uvicorn blackjack_server:app --reload

## Testen
### Spiel testen
Server starten
cd examples
python3 test_blackjack.py
### Responses testen
Server starten
cd examples
python3 client_demo.py


## Endpunkte
siehe docs/api.md

# Client
bearbeitet von Kian Shams Masjedi

Ziel war es einen Client zu erstellen, über welchen man unsere Blackjack Instanz spielen kann

#Was wurde umgesetzt

-Man kann eine Lobby erstellen oder einer Lobby beitreten
-Man kann Chips wetten
-Man kann mit bis zu 4 Leuten Blackjack spielen
