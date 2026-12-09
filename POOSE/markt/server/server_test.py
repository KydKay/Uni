import requests

BASE_URL = "http://127.0.0.1:8000"

# 1. Benutzer registrieren
print("== Registrierung ==")
res = requests.post(f"{BASE_URL}/register/", json={
    "username": "alice",
    "password": "pass123",
    "balance": 10000
})
print(res.status_code, res.json())

# 2. Login versuchen
print("\n== Login ==")
res = requests.post(f"{BASE_URL}/login/", json={
    "username": "alice",
    "password": "pass123"
})
print(res.status_code, res.json())

# 3. Alle Items im Markt auflisten
print("\n== Alle Items anzeigen ==")
res = requests.get(f"{BASE_URL}/items/")
print(res.status_code)
items = res.json()
print(f"Anzahl Items im Markt: {len(items)}")

# 4. Erstes Item kaufen
if items:
    item_id = items[0]['id']
    print(f"\n== Item kaufen (ID {item_id}) ==")
    res = requests.post(f"{BASE_URL}/buy_from_market/", json={
        "username": "alice",
        "item_id": item_id
    })
    print(res.status_code, res.json())

# 5. Inventar anzeigen
print("\n== Inventar anzeigen ==")
res = requests.get(f"{BASE_URL}/inventory/alice")
print(res.status_code, res.json())

# 6. Item verkaufen
if items:
    item_id = items[0]['id']
    print(f"\n== Item verkaufen (ID {item_id}) ==")
    res = requests.post(f"{BASE_URL}/sell_to_market/", json={
        "username": "alice",
        "item_id": item_id
    })
    print(res.status_code, res.json())

# 7. Globalchat Nachricht senden
print("\n== Nachricht senden ==")
res = requests.post(f"{BASE_URL}/globalchat/send/", json={
    "sender": "alice",
    "content": "Hallo aus dem Chat!"
})
print(res.status_code, res.json())

# 8. Chatverlauf abrufen
print("\n== Chatverlauf ==")
res = requests.get(f"{BASE_URL}/globalchat/history/")
print(res.status_code, res.json())
