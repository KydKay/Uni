# Marktplatz REST API

## POST /register/
Registriert einen neuen Benutzer im Marktplatz.
### Request
{
  "username": "string",
  "password": "string",
  "balance": 100.0
}
### Response:
{
  "message": "User <username> registered."
}


## POST /login/
Authentifiziert einen Benutzer mit Benutzernamen und Passwort.
### Request
{
  "username": "string",
  "password": "string"
}
### Response:
{
  "message": "Login successful"
}


## POST /trade/
Handel (Kauf) eines Items zwischen zwei Benutzern.
### Request
{
  "buyer": "Alice",
  "seller": "Bob",
  "item_id": 1,
  "price": 50.0
}
### Response:
{
  "message": "Trade successful"
}


## GET /balance/{username}
Gibt den aktuellen Kontostand des Benutzers zurück.
### Response:
{
  "balance": 100.0
}


## GET /items/
Gibt eine Liste aller verfügbaren Itemtypen im Marktplatz zurück.
Jeder Itemtyp ist unbegrenzt verfügbar und wird eindeutig durch eine feste ID identifiziert.
Die angezeigten Werte (Preis, Drift, Volatilität) basieren auf dem aktuellen simulierten Marktpreis.
### Response:
[
  {
    "id": 1,
    "name": "Gold",
    "value": 1023.45,
    "drift": 0.002,
    "volatility": 0.01
  },
  {
    "id": 2,
    "name": "Silber",
    "value": 504.22,
    "drift": 0.0015,
    "volatility": 0.02
  },
  ...
]



## GET /inventory/{username}
Listet alle Items im Inventar eines Benutzers.
### Response:
[
  {
    "id": 1,
    "name": "Gold Coin",
    "value": 50.0
  },
  ...
]

## POST /sell_to_market
Ein Benutzer verkauft ein Item aus seinem Inventar an den Marktplatz. Der aktuelle Marktwert des Items wird dem Guthaben des Benutzers gutgeschrieben, und das Item wird aus seinem Inventar entfernt.
### Request
{
  "username": "alice",
  "item_id": 3
}
### Response:
{
  "message": "Alice sold Item Diamant for 2034.22 POOSE.",
  "balance": 6523.75
}

## POST /buy_from_market
Kaufe ein Item direkt vom Marktplatz (System) zum aktuellen Marktpreis. Der Kauf erfolgt nicht über einen anderen Nutzer, sondern vom "System"-Angebot selbst.
### Request
{
  "username": "alice",
  "item_id": 3
}
### Response:
{
  "message": "Alice bought Item Diamant from the market for 2034.22 POOSE.",
  "balance": 6523.75
}


## POST /globalchat/send/
Sendet eine Nachricht in den öffentlichen globalen Chat.
### Request
{
  "sender": "alice",
  "content": "Hallo zusammen!"
}
### Response:
{
  "message": "Message sent to global chat"
}


## GET /globalchat/history/
Ruft den gesamten Nachrichtenverlauf des Globalchats ab.
### Response:
[
  {
    "sender": "alice",
    "content": "Hallo zusammen!",
    "timestamp": "2025-07-09T15:12:03"
  },
  {
    "sender": "bob",
    "content": "Hi!",
    "timestamp": "2025-07-09T15:13:22"
  }
]
