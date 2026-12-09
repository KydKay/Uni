import requests

BASE_URL = "http://127.0.0.1:8000"

# 1. Lobby erstellen
response = requests.post(f"{BASE_URL}/lobby/create")
lobby_id = response.json()["lobby_id"]
print(f"Lobby erstellt mit ID: {lobby_id}")

# 2. Spieler Alice beitreten lassen
response = requests.post(f"{BASE_URL}/lobby/{lobby_id}/join", json={"player_name": "Alice"})
print("Alice joined:", response.json())

# 3. Spieler Bob beitreten lassen
response = requests.post(f"{BASE_URL}/lobby/{lobby_id}/join", json={"player_name": "Bob"})
print("Bob joined:", response.json())

# 4. Spiel starten
response = requests.post(f"{BASE_URL}/game/{lobby_id}/start")
print("Spiel gestartet:", response.json())

# 5. Alice zieht eine Karte ("hit")
response = requests.post(f"{BASE_URL}/game/{lobby_id}/action", json={"player_name": "Alice", "action": "hit"})
print("Alice hit:", response.json())

# 6. Alice sagt "stand"
response = requests.post(f"{BASE_URL}/game/{lobby_id}/action", json={"player_name": "Alice", "action": "stand"})
print("Alice stand:", response.json())

# 7. Bob zieht ("hit")
response = requests.post(f"{BASE_URL}/game/{lobby_id}/action", json={"player_name": "Bob", "action": "hit"})
print("Bob hit:", response.json())

# 8. Status für Alice abfragen
response = requests.get(f"{BASE_URL}/game/{lobby_id}/status/Alice")
print("Status Alice:\n", response.json()["state"])

# 9. Status für Bob abfragen
response = requests.get(f"{BASE_URL}/game/{lobby_id}/status/Bob")
print("Status Bob:\n", response.json()["state"])

# 10. Vollständigen Spielstatus abfragen (inkl. Chips, Karten aller Spieler)
response = requests.get(f"{BASE_URL}/game/{lobby_id}/fullstatus")
print("Vollständiger Spielstatus:\n", response.json()["state"])

# 11. Dealer spielt
response = requests.post(f"{BASE_URL}/game/{lobby_id}/dealer")
print("Dealer spielt:", response.json())

# 12. Spielstatus nach dealerPlay nochmal abfragen
response = requests.get(f"{BASE_URL}/game/{lobby_id}/fullstatus")
print("Status nach dealerPlay:\n", response.json()["state"])

# 13. Gewinner ermitteln
response = requests.get(f"{BASE_URL}/game/{lobby_id}/result")
print("Gewinner:", response.json())





