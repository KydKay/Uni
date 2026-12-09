# Blackjack REST API

## POST /lobby/create
Erstellt eine neue Spielinstanz.
### Request
{
  "lobby_id": "uuid-string"
}
### Response:
{
  "message": "Lobby spiel123 erstellt"
}



## POST /lobby/{lobby_id}/join
Spieler tritt einer Lobby bei.
### Request
{
  "lobby_id": "spiel123",
  "player_name": "Anna"
}
### Response
{
  "message": "Anna ist der Lobby spiel123 beigetreten"
}


## POST /game/{lobby_id}/start
Startet das Spiel in einer Lobby. Jeder Spieler bekommt zwei Karten.
### Request
{
  "lobby_id": "spiel123"
}
### Response
{
  "message": "Spiel gestartet in Lobby spiel123"
}


## POST /game/{lobby_id}/action
Spieler führt eine Aktion (hit, stand) aus.
### Request
{
  "lobby_id": "spiel123",
  "player_name": "Anna",
  "action": "hit"
}
### Response
{
  "result": "Anna nimmt eine Karte. Neuer Punktestand: 17"
}


## GET /game/{lobby_id}/status/{player_name}
Fragt den aktuellen Status für einen Spieler in einer Lobby ab.
### Response
{
  "state": "Deine Karten: 10♦ 7♣ \nPunktestand: 17\nChips: 150\nDu bist am Zug.\n"
}

## GET /game/{lobby_id}/result
### Response
{
  "state": "Das Spiel läuft noch"
}
oder
{
  "state": "Spiel beendet",
  "winners": ["Alice", "Bob"]
}


## POST /game/{lobby_id}/dealer
### Request
{
  "lobby_id": "spiel123"
}
### Response
{
  "message": "Dealer hat gespielt"
}


## GET /game/{lobby_id}/fullstatus
### Request
{
  "lobby_id": "spiel123"
}
### Response
{
  "state": "[Alice Status]\nKarten: 10♠ 6♣\nPunkte: 16\nChips: 90\n→ Am Zug\n\n[Bob Status]\nKarten: 9♦ 8♣\nPunkte: 17\nChips: 110\n→ Wartet\n\n[Dealer Status]\nKarten: Q♠ [?]\nPunkte: ?\n"
}


## GET /game/{lobby_id}/chips/{player_name}
### Request
{
  "lobby_id": "spiel123",
  "player_name": "Anna"
}
### Response
{
  "player_name": "Alice",
  "chips": 90
}


## POST /game/{lobby_id}/chips/{player_name}
### Request
{
  "player_name": "Bob",
  "amount": -15
}
### Response
{
  "message": "Chipstand von Bob wurde um -15 angepasst. Neuer Stand: 85"
}

## GET /game/{lobby_id}/dealer/status
### Request
{
  "lobby_id": "spiel123"
}
### Response
{
  "dealer_cards": ["10H", "?", ...], // Liste der Karten, "?" für verdeckte Karten
  "score": "?" // Punktestand oder tatsächliche Zahl, je nach Spielstatus
}

## GET /game/{lobby_id}/score/{player_name}
### Request
{
  "lobby_id": "spiel123",
  "player_name": "Anna"
}
### Response
{
  "score": 17
}



## Fehlerantworten (Beispiele)
### Beispiel: Lobby existiert nicht
{
  "detail": "Lobby nicht gefunden"
}
