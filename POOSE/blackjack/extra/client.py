import requests

BASE_URL = "http://127.0.0.1:8000"

# Main, welche beim starten vom Client aufgerufen wird
def main():
    # Fragt ob man eine Lobby erstellen will, oder einer Lobby beitreten will
    print("Eröffne eine Lobby mit 'create', oder tritt einer bei in dem du die Lobby-ID eingibst!")
    answer = input()
    
    # Array mit Spielernamen machen
    Spieler = []

    # Erstellt eine Lobby
    if answer == "create":
        response = requests.post(f"{BASE_URL}/lobby/create")
        lobby_id = response.json()["lobby_id"]
        print(f"Lobby erstellt, Lobby ID: {lobby_id}")
        print()
        name = input(f"Name: ")
        response = requests.post(f"{BASE_URL}/lobby/{lobby_id}/join", json={"player_name": name})
        print(f"{name} ist Lobby {lobby_id} beigetreten!")
        print()
        Spieler.append(name)
        
        
    # Prüft ob eine eingegeben Lobby ID existiert oder ob das Spiel bereits gestartet wurde
    else:
        lobby_id = answer
        name = input(f"Name: ")
        response = requests.post(f"{BASE_URL}/lobby/{answer}/join", json={"player_name": name})
        if response.status_code == 200:
            print(f"{name} ist Lobby {lobby_id} beigetreten!")
            print()
        elif response.status_code == 400:
            print("Error: Spiel bereits gestartet")
            return
        else:
            print("Error: Lobby nicht gefunden")
            return

    # Fragt ob man weitere Spiele der Lobby hinzufügen will, oder ob man das Spiel starten will
    answer = ""
    i = 1
    while answer != "start":
        print("Füge weitere Spieler hinzu, oder starte das Spiel mit 'start'!")
        answer = input()
        if answer == "start":
            response = requests.post(f"{BASE_URL}/game/{lobby_id}/start")
            print("Spiel gestartet!")
            print("---------------------------------------------------------------------")
            print()
        else:
            if i < 4:
                response = requests.post(f"{BASE_URL}/lobby/{lobby_id}/join", json={"player_name": answer})
                Spieler.append(answer)
                i = i + 1
                print(f"{answer} ist Lobby {lobby_id} beigetreten!")
                print()
            else:
                print("Maximale Anzahl von Spielern erreicht! (4)")
                print()

    # Chips printen und fragen wie viel man wetten will
    Wetten = []
    idx = 0

    for i in Spieler:
        response = requests.get(f"{BASE_URL}/game/{lobby_id}/chips/{i}")
        print(f"{i} Chips: {response.json()["chips"]}")
        chips = response.json()["chips"]
        answer = 9999999
        while int(answer) > int(chips) or int(answer) < 1:
            print("Wie viel willst du wetten?")
            answer = input()
            int(answer)
            if int(answer) > int(chips):
                print("Error: nicht genügend Chips, versuche nochmal!")
                print()
            elif int (answer) < 1:
                print("Error: Mindestens 1 Chips wetten!")
        
        Wetten.append(int(answer))
        idx = idx + 1

        print("---------------------------------------------------------------------")
        print()


        
    # Alle Karten (Status) printen
    response = requests.get(f"{BASE_URL}/game/{lobby_id}/fullstatus") 
    print(response.json()["state"])
    print("---------------------------------------------------------------------")
    print()

    # Spieler Spielzüge
    for i in Spieler:
        answer = ""
        while answer != "stand":
            print(f"{i}s Zug:")
            print()
            response = requests.get(f"{BASE_URL}/game/{lobby_id}/status/{i}")
            print(response.json()["state"])
            print()
            print("'hit' oder 'stand'!")
            answer = input()
            if answer == "hit":
                response = requests.post(f"{BASE_URL}/game/{lobby_id}/action", json={"player_name": i, "action": "hit"})
                print(response.json()["result"])
                print()

            
            elif answer == "stand":
                print()
                response = requests.post(f"{BASE_URL}/game/{lobby_id}/action", json={"player_name": i, "action": "stand"})
                print(response.json()["result"])
                print()
            else:
                print("Error: Befehl nicht gefunden, versuche es nochmal!")
                print()
            print("---------------------------------------------------------------------")

    # Dealer Spielzug
    response = requests.post(f"{BASE_URL}/game/{lobby_id}/dealer")
    print(response.json()["message"])
    response = requests.get(f"{BASE_URL}/game/{lobby_id}/dealer/status")
    print(response.json()["dealer_cards"])
    print(response.json()["score"])
    dealer_score = response.json()["score"]


    # Spiel beenden
    response = requests.get(f"{BASE_URL}/game/{lobby_id}/result")
    print(response.json()["state"])
    print(f"Gewinner: {response.json()["winners"]}")
    print("---------------------------------------------------------------------")
    print()

    # Abrechnung der Chips
    idx = 0
    for i in Spieler:
        response = requests.get(f"{BASE_URL}/game/{lobby_id}/score/{i}")
        punkte = response.json()["score"]
        # Falls Dealer und Spieler nicht busten, aber Spieler mehr Punkte hat
        if int(punkte) > int(dealer_score) and int(punkte) < 22:
            response = requests.post(f"{BASE_URL}/game/{lobby_id}/chips/{i}/adjust", json={"amount": Wetten[idx]-10})
            print(response.json()["message"])
            print(response.json()["new_chips"])
            print("---------------------------------------------------------------------")
            print()
            idx = idx + 1
        
        # Falls Dealer busted und Spieler nicht
        elif int(dealer_score)>21 and int(punkte) < 22:
            response = requests.post(f"{BASE_URL}/game/{lobby_id}/chips/{i}/adjust", json={"amount": Wetten[idx]-10})
            print(response.json()["message"])
            print(response.json()["new_chips"])
            print("---------------------------------------------------------------------")
            print()
            idx = idx + 1

        # Falls man busted oder weniger Punkte als Dealer hat
        elif int(punkte) > 21 or int(punkte) < int(dealer_score):
            response = requests.post(f"{BASE_URL}/game/{lobby_id}/chips/{i}/adjust", json={"amount": -Wetten[idx]+10})       
            print(response.json()["message"])
            print(response.json()["new_chips"])
            print("---------------------------------------------------------------------")
            print()
            idx = idx + 1

        # Falls Dealer und Spieler gelich viele Punkte haben und nicht busted sind
        elif int(punkte) == int(dealer_score) and int(punkte) < 22:
            print(f"{i} hat gleich viele Punkte wie der Dealer, Chips bleiben gleich!")
            print(response.json()["new_chips"])
            print("---------------------------------------------------------------------")
            print()
            idx = idx + 1

    




if __name__ == '__main__':
  main()
