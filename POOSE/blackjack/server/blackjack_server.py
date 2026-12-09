from fastapi import FastAPI, HTTPException    # zur Erstellung REST-API und Fehlerrückgabe mit HTTP-Statuscodes
from pydantic import BaseModel                # Umwandlung JSON von Client in Python-Objekte
from blackjack_module import Game             # Blackjack Spiellogik importieren
import uuid                                   # eindeutige IDs für Spielelobbys 



app = FastAPI(title="Blackjack REST Server")    # neue API-Instanz erstellt


# dictionary zur globalen Verwaltung aller Spielinstanzen  (key=lobby_id, value=Game-Instanz)
games = {}




# Datenmodelle für Requests/Responses
# Validierung der Ausgaben von Endpunkten
# Antwortmodell für Erstellen einer Lobby, gibt generierte Lobby-ID zurück
class CreateLobbyResponse(BaseModel):
    lobby_id: str

# Modell für Beitritts-Request, erwartet Spielernamen
class JoinRequest(BaseModel):
    player_name: str

# Modell für Spieleraktionen während Spiel, Spielername + Aktion
class ActionRequest(BaseModel):
    player_name: str
    action: str  # hit oder stand

# Modell für Chipsanpassungsrequest, erwartet Anzahl zu ändernder Chips
class ChipAdjustRequest(BaseModel):
    amount: int  # Positiv oder negativ   





# Endpoints und Logik
# erstellt neue Spielinstanz und speichert sie unter eindeutiger ID, gibt ID an Client zurück
# von Client mit "POST /lobby/create" aufgerufen, um neue Lobby zu erstellen, Rückgabe muss CreateLobbyResponse sein
@app.post("/lobby/create", response_model=CreateLobbyResponse)
def create_lobby():
    lobby_id = str(uuid.uuid4())    # erzeugt zufällige eindeutige UUID, Umwandlung in string
    games[lobby_id] = Game()        # neue Spiel-Instanz vorbereiten und im dictionary (der zentralen Spielverwaltung) speichern
    return {"lobby_id": lobby_id}   # gibt dictionary mit der generierten Lobby-ID zurück (als JSON an Client)

# Spieler tritt Lobby bei
@app.post("/lobby/{lobby_id}/join")
def join_lobby(lobby_id: str, req: JoinRequest):     # lobby_ID aus URL holen und mit JoinRequests JSON-Input validieren, Fehler wenn player_name fehlt
    # wenn Lobby-ID ungültig (nicht in dictionary) Fehlermeldung an Client:
    if lobby_id not in games:
        raise HTTPException(status_code=404, detail="Lobby nicht gefunden")
   
    # Spieler registrieren mit addPlayer() der Game-Instanz
    try:
        games[lobby_id].addPlayer(req.player_name)
    
    # Fehlerbehandlung beim Hinzufügen (fall Spiel schon läuft etc)     
    except Exception as e:
        raise HTTPException(status_code=400, detail=str(e))
    
    # Erfolgsnachricht zurückgeben, wenn alles geklappt hat
    return {"message": f"{req.player_name} ist Lobby {lobby_id} beigetreten"}

# Spiel wird für eine bestimmte Lobby gestartet
@app.post("/game/{lobby_id}/start")   
def start_game(lobby_id: str):     # lobby_ID aus URL holen
    # wenn Lobby_ID ungültig Fehlermeldung:
    if lobby_id not in games:
        raise HTTPException(status_code=404, detail="Lobby nicht gefunden")
    
    # startGame() der zugehörigen Game-Instanz aufrufen
    try:
        games[lobby_id].startGame()
    
    # Fehlerbehandlung, wenn Spielregeln verletzt (zu wenig Spieler etc)
    except Exception as e:
        raise HTTPException(status_code=400, detail=str(e))
    
    # Erfolgsnachricht zurückgeben, wenn alles geklappt hat
    return {"message": "Spiel gestartet"}

# Spieleraktion wird ausgeführt (hit oder stand)
@app.post("/game/{lobby_id}/action")
def game_action(lobby_id: str, req: ActionRequest):     # lobby_ID aus URL holen und mit ActionInput JSON-Input validieren, Fehler wenn player_name oder action fehlt
    # wenn Lobby_ID ungültig Fehlermeldung:
    if lobby_id not in games:
        raise HTTPException(status_code=404, detail="Lobby nicht gefunden")
    
    # playerMove() der zugehörigen Game-Instanz aufrufen 
    # Ergebnis der Aktion zurückgeben (neue Karten, Spielstatus etc)
    try:
        result = games[lobby_id].playerMove(req.player_name, req.action)
        return {"result": result}
    
    # Fehlerbehandlung, wenn Spielregeln verletzt (ungültige Aktion etc)
    except Exception as e:
        raise HTTPException(status_code=400, detail=str(e))

# zeigt aktuellen Spielstatus eines bestimmten Spielers in einer Lobby
@app.get("/game/{lobby_id}/status/{player_name}")  # lobby_ID und player_name aus URL holen
def game_status(lobby_id: str, player_name: str):
    # wenn Lobby_ID ungültig Fehlermeldung:
    if lobby_id not in games:
        raise HTTPException(status_code=404, detail="Lobby nicht gefunden")
    
    game = games[lobby_id]
    players = game.getPlayers()

    # wenn player_name ungültig Fehlermeldung:
    if player_name not in players:
        raise HTTPException(status_code=404, detail="Spieler nicht gefunden")

    
    # getState() für bestimmten Spieler aufrufen, um individuellen Zustand zu bekommen (Hand, Punkte, fertig etc)
    # Rückgabe des Zustands
    try:
        state = game.getState(player_name)
        return {"state": state}
    
    # Fehlerbehandlung (Spieler nicht gefunden etc)
    except Exception as e:
        raise HTTPException(status_code=400, detail=str(e))

# gibt Endergebnis des Spiels zurück
@app.get("/game/{lobby_id}/result")
def get_result(lobby_id: str):   # lobby_ID aus URL holen
    # wenn Lobby_ID ungültig Fehlermeldung:
    if lobby_id not in games:
        raise HTTPException(status_code=404, detail="Lobby nicht gefunden")
    
    # gewünschte Lobby
    game = games[lobby_id]
    
    # Rückmeldung, falls Spiel noch nicht vorbei
    if not game.isFinished():
        return {"state": "Das Spiel läuft noch"}
    
    # Aufruf getWinners, um Gewinner zu ermitteln
    # Rückgabe Gewinner 
    winners = game.getWinners()
    return {"state": "Spiel beendet", "winners": winners}

# lässt den Dealer spielen
@app.post("/game/{lobby_id}/dealer")
def dealer_play(lobby_id: str):   # lobby_ID aus URL holen
    # wenn Lobby_ID ungültig Fehlermeldung:
    if lobby_id not in games:
        raise HTTPException(status_code=404, detail="Lobby nicht gefunden")
    
    # dealerPlay aufrufen, um Dealer-Aktion auszuführen
    # Rückgabe Erfolgsnachricht
    try:
        games[lobby_id].dealerPlay()
        return {"message": "Dealer hat gespielt"}

    # Fehlerbehandlung   
    except Exception as e:
        raise HTTPException(status_code=400, detail=str(e))

# gibt den gesamten Status zurück
@app.get("/game/{lobby_id}/fullstatus")
def full_status(lobby_id: str):   # lobby_ID aus URL holen
    # wenn Lobby_ID ungültig Fehlermeldung:
    if lobby_id not in games:
        raise HTTPException(status_code=404, detail="Lobby nicht gefunden")
    
    # getFullGameStatus() aufrufen, um gesamten Spielzustand zu bekommen (Hände, Punkte, Chips, fertig etc)
    # Rückgabe des Zustands
    try:
        return {"state": games[lobby_id].getFullGameStatus()}

    # Fehlerbehandlung    
    except Exception as e:
        raise HTTPException(status_code=400, detail=str(e))

# Chips anzeigen
@app.get("/game/{lobby_id}/chips/{player_name}")
def get_chips(lobby_id: str, player_name: str):  # lobby_ID und player_name aus URL holen
    # wenn Lobby_ID ungültig Fehlermeldung:
    if lobby_id not in games:
        raise HTTPException(status_code=404, detail="Lobby nicht gefunden")
    
    game = games[lobby_id]
    players = game.getPlayers()

    # wenn player_name ungültig Fehlermeldung:
    if player_name not in players:
        raise HTTPException(status_code=404, detail="Spieler nicht gefunden")

    # Aufruf getChips, um Anzahl der Chips eines Spielers zu erhalten
    # Rückgabe Anzahl Chips
    try:
        player = players[player_name]
        return {"chips": player.getChips()}
    
    # Fehlerbehandlung 
    except Exception as e:
        raise HTTPException(status_code=400, detail=str(e))

# Chips verändern
@app.post("/game/{lobby_id}/chips/{player_name}/adjust")
def adjust_chips(lobby_id: str, player_name: str, req: ChipAdjustRequest):    # lobby_ID, player_name und Chipsanzahl aus URL holen
    # wenn Lobby_ID ungültig Fehlermeldung:
    if lobby_id not in games:
        raise HTTPException(status_code=404, detail="Lobby nicht gefunden")
    
    game = games[lobby_id]

    # Aufruf adjustPlayerChips, um die Chipsanzahl eines Spielers zu verändern
    # Rückgabe Erfolgsnachricht und neue Chipsanzahl
    try:
        new_chips = game.adjustPlayerChips(player_name, req.amount)  
        return {
            "message": f"Chips von {player_name} angepasst",
            "new_chips": new_chips
        }

    # Fehlerbehandlung 
    except Exception as e:
        raise HTTPException(status_code=400, detail=str(e))

# zeigt aktuellen Spielstatus des Dealers
@app.get("/game/{lobby_id}/dealer/status")
def dealer_status(lobby_id: str):   # lobby_ID aus URL holen
    # wenn Lobby_ID ungültig Fehlermeldung: 
    if lobby_id not in games:
        raise HTTPException(status_code=404, detail="Lobby nicht gefunden")
    
    game = games[lobby_id]
    dealer = game.getDealer()

    # Wenn Dealer noch nicht gespielt hat → Karte verstecken
    if not dealer.getHandSize():
        return {"dealer_cards": [], "score": 0}

    if not game.isFinished():  
        return {
            "dealer_cards": [dealer.getFirstCard().toString(), "?"],
            "score": "?"
        }

    # Wenn Dealer fertig gespielt hat → alles zeigen
    return {
        "dealer_cards": dealer.handToString().strip().split(" "),
        "score": dealer.getScore()
    }

# gibt einzeln den Score eines Spielers zurück 
@app.get("/game/{lobby_id}/score/{player_name}")
def get_player_score(lobby_id: str, player_name: str):
    # wenn Lobby_ID ungültig Fehlermeldung:
    if lobby_id not in games:
        raise HTTPException(status_code=404, detail="Lobby nicht gefunden")

    game = games[lobby_id]
    players = game.getPlayers()

    # wenn player_name ungültig Fehlermeldung:
    if player_name not in players:
        raise HTTPException(status_code=404, detail="Spieler nicht gefunden")

    # Aufruf getScore, um Score eines Spielers zu erhalten
    # Rückgabe des Scores
    score = players[player_name].getScore()
    return {"score": score}
