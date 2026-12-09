import requests
import time

BASE_URL = "http://127.0.0.1:8000"

def create_lobby():
    resp = requests.post(f"{BASE_URL}/lobby/create")
    resp.raise_for_status()
    lobby_id = resp.json()['lobby_id']
    print(f"Lobby erstellt: {lobby_id}")
    return lobby_id

def join_lobby(lobby_id, player_name):
    resp = requests.post(f"{BASE_URL}/lobby/{lobby_id}/join", json={"player_name": player_name})
    resp.raise_for_status()
    print(f"{player_name} ist der Lobby beigetreten")

def start_game(lobby_id):
    resp = requests.post(f"{BASE_URL}/game/{lobby_id}/start")
    resp.raise_for_status()
    print("Spiel gestartet")

def player_action(lobby_id, player_name, action):
    resp = requests.post(f"{BASE_URL}/game/{lobby_id}/action", json={"player_name": player_name, "action": action})
    resp.raise_for_status()
    result = resp.json()['result']
    print(f"{player_name} macht {action}: {result}")

def get_status(lobby_id, player_name):
    resp = requests.get(f"{BASE_URL}/game/{lobby_id}/status/{player_name}")
    resp.raise_for_status()
    state = resp.json()['state']
    print(f"Status für {player_name}: {state}")

def get_chips(lobby_id, player_name):
    resp = requests.get(f"{BASE_URL}/game/{lobby_id}/chips/{player_name}")
    resp.raise_for_status()
    chips = resp.json()['chips']
    print(f"{player_name} hat {chips} Chips")
    return chips

def adjust_chips(lobby_id, player_name, amount):
    resp = requests.post(f"{BASE_URL}/game/{lobby_id}/chips/{player_name}/adjust", json={"amount": amount})
    resp.raise_for_status()
    data = resp.json()
    print(f"{data['message']}, neue Chipsanzahl: {data['new_chips']}")
    return data['new_chips']

def get_dealer_status(lobby_id):
    resp = requests.get(f"{BASE_URL}/game/{lobby_id}/dealer/status")
    resp.raise_for_status()
    data = resp.json()
    print(f"Dealer Karten: {data['dealer_cards']}, Score: {data['score']}")
    return data


def main():
    lobby_id = create_lobby()
    join_lobby(lobby_id, "Alice")
    join_lobby(lobby_id, "Bob")

    start_game(lobby_id)

    # Chips anzeigen
    get_chips(lobby_id, "Alice")
    get_chips(lobby_id, "Bob")

    # Chips verändern
    adjust_chips(lobby_id, "Alice", 50)
    adjust_chips(lobby_id, "Bob", -30)

    # Chips erneut anzeigen
    get_chips(lobby_id, "Alice")
    get_chips(lobby_id, "Bob")

    # Beispiel-Spielzug
    player_action(lobby_id, "Alice", "hit")
    get_status(lobby_id, "Alice")

    player_action(lobby_id, "Alice", "stand")
    get_status(lobby_id, "Alice")

    player_action(lobby_id, "Bob", "hit")
    get_status(lobby_id, "Bob")

    player_action(lobby_id, "Bob", "stand")
    get_status(lobby_id, "Bob")

    # Dealer Status abfragen
    get_dealer_status(lobby_id)

if __name__ == "__main__":
    main()
