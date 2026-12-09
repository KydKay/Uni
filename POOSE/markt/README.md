# Server 
Amelie 

## Server starten
(mkdir build
cd build
cmake ..
make
cd ..)
cd server
uvicorn server:app --reload

## Testen
### Server testen
Server starten
cd server
python3 demo_client.py
python3 server_test.py
### Wertänderung testen
Server starten
cd examples
python3 item_value_tracker.py


## Endpunkte
siehe docs/api.md


## Client
bearbeitet von Kian Shams Masjedi
Ziel war es einen Client zu erstellen, über welchen man unseren Markt benutzen kann.
Zusätslich habe ich den CLient noch mit QT als Fenster gestaltet

## Was wurde umgesetzt
- Man kann sich registrieren/einloggen
- Man kann den Preis von Gütern einsehen und diese kaufen und verkaufen
- Man kann Nachrichten in den globalen Chat schreiben und Nachrichten empfangen
