from fastapi import FastAPI, HTTPException
from pydantic import BaseModel  
from typing import List
from datetime import datetime
from collections import defaultdict
import asyncio
import marktplatz as mb

app = FastAPI()  # Initialisierung FastAPI-Anwendung
market = mb.Marketplace()   # Instanz vom Marktplatz erstellen

# Globalchat auf Server-Ebene
global_messages = []


# ==== KONSTANTEN FÜR RANDOM WALK SIMULATION ====
DT = 1.0              # Zeitschritt der Simulation in Sekunden (jedes Update = 1sek in "finanzieller Welt")
UPDATE_INTERVAL = 10.0 # Wie oft Preise aktualisiert werden (in Sekunden)


# ==== MODELS ====

# Datenmodell für die Registrierung eines neuen Benutzers
class UserCreate(BaseModel):
    username: str
    password: str
    balance: float

# Datenmodell für Login-Anfragen
class LoginRequest(BaseModel):
    username: str
    password: str

# Datenmodell für Handelsanfragen zwischen Nutzern
class TradeRequest(BaseModel):
    buyer: str
    seller: str
    item_id: int
    price: float

# Datenmodell für Itemverkauf
class SellToMarketRequest(BaseModel):
    username: str
    item_id: int

# Datenmodell für Itemkauf
class BuyFromMarketRequest(BaseModel):
    username: str
    item_id: int

# Datenmodell zum Senden einer Chatnachricht
class GlobalMessageSend(BaseModel):
    sender: str
    content: str

# Datenmodell zum Chatabruf
class GlobalMessageResponse(BaseModel):
    sender: str
    content: str
    timestamp: datetime




# ==== API ENDPOINTS ====

# Benutzerregistrierung 
@app.post("/register/")
def register_user(user: UserCreate):  # erwartet username und password

    if market.getUser(user.username):  # gibt true zurück wenn Name bereits vorhanden, dann Fehlermeldung
        raise HTTPException(status_code=400, detail="Username already taken")
   
    new_user = mb.User(user.username, user.password, user.balance)  # neuen User erstellen
    market.registerUser(new_user) # fügt User dem Marktplatz hinzu

    # Erfolgsnachricht
    return {"message": f"User {user.username} registered."}


# Benutzer-Login
@app.post("/login/")
def login(login_data: LoginRequest):  # erwartet Login Request
    user = market.getUser(login_data.username) # holt Benutzer mit entsprechenedm Nutzernamen

    if not user or not user.checkPassword(login_data.password):   # wenn Nutzer nicht existiert oder Passwort falsch Fehlermeldung
        raise HTTPException(status_code=401, detail="Invalid username or password")

    # Erfolgsnachricht
    return {"message": "Login successful"}


# Handel durchführen (Kauf eines Items von einem anderen Nutzer)
@app.post("/trade/")
def trade_items(trade: TradeRequest):  # erwartet Trade Request
    success = market.trade(trade.buyer, trade.seller, trade.item_id, trade.price)  # führt den Handel aus
    
    # Fehlermeldung falls Handel nicht erfolgreich
    if not success:  
        raise HTTPException(status_code=400, detail="Trade failed")

    # Erfolgsnachricht
    return {"message": "Trade successful"}


# Kontostand eines Benutzers abrufen
@app.get("/balance/{username}")
def get_balance(username: str):
    user = market.getUser(username)  # holt Benutzer
    
    # fehler falls Nutzer nicht existiert
    if not user:
        raise HTTPException(status_code=404, detail="User not found")

    # gibt Kontostand zurück
    return {"balance": user.getAccount().getBalance()}


# Alle Items im Marktplatz auflisten
@app.get("/items/")
def get_all_items():
    # Item-Liste wird manuell ausgelesen
    result = []

    # Schleife über die Items aus dem dict 
    for type_id, type_def in ITEM_TYPES.items():
        # fügt sie in die Liste ein
        result.append({
            "id": type_id,
            "name": type_def["name"],
            "value": round(current_prices[type_def["name"]], 2),
            "drift": type_def["drift"],
            "volatility": type_def["volatility"]
        })

    # gibt Liste gefundener Items zurück
    return result


# Inventar eines Benutzers abrufen
@app.get("/inventory/{username}")
def get_inventory(username: str):
    user = market.getUser(username)  # holt Benutzer
    
    # Fehler falls User nicht vorhanden
    if not user:
        raise HTTPException(status_code=404, detail="User not found")
    
    # holt alle Items im Inventar und fügt relevante Infos in ein Dictionary ein
    inventory = [{
        "id": item.getId(),
        "name": item.getName(),
        "value": round(item.getValue(), 2),  # rundet den Wert auf 2 Dezimalstellen, um Euro gut darzustellen
        "drift": item.getDrift(),
        "volatility": item.getVolatility()
    } for item in user.getInventory()]  # holt Itemliste des Benutzers, Schleife über jedes Item im Inventar
    
    # gibt Items zurück
    return inventory



# Item verkaufen
@app.post("/sell_to_market/")
def sell_to_market(data: SellToMarketRequest):  # erwartet Item und User
    user = market.getUser(data.username)  # holt Benutzer
    
    # Fehler falls Nutzer nicht existiert
    if not user:
        raise HTTPException(status_code=404, detail="User not found")
    
    item = market.getItem(data.item_id)  # holt Item
    
    # Fehler falls Item nicht existiert
    if not item:
        raise HTTPException(status_code=404, detail="Item not found")
    
    # überprüfen, ob User das Item überhaupt besitzt
    if not user.removeItem(data.item_id):
        raise HTTPException(status_code=400, detail="User does not own this item")
    
    price = current_prices.get(item.getName(), item.getValue())  # holt Marktpreis

    # Geld gutschreiben
    user.getAccount().deposit(price)

    # Erfolgsnachricht 
    return {
    "message": f"{user.getUsername()} sold item {item.getName()} for {round(price, 2)} POOSE.",
    "balance": round(user.getAccount().getBalance(), 2)
    }


# Item kaufen
@app.post("/buy_from_market/")
def buy_from_market(data: BuyFromMarketRequest):  # erwartet User und Item
    user = market.getUser(data.username)  # holt Nutzer

    # Fehler falls Nutzer nicht gefunden
    if not user:
        raise HTTPException(status_code=404, detail="User not found")

    item = market.getItem(data.item_id)  # holt Item

    # Fehler falls Item nicht im Markt verfügbar
    if not item:
        raise HTTPException(status_code=404, detail="Item not found")

    price = current_prices.get(item.getName(), item.getValue())  # holt Marktpreis
    account = user.getAccount()  # hohlt Nutzeraccount

    # Fehler falls nicht Nutzer genug Geld hat
    if account.getBalance() < price:
        raise HTTPException(status_code=400, detail="Insufficient balance")

    # Geld abbuchen
    account.withdraw(price)

    # Item ins Inventar legen 
    copied_item = mb.Item(
        item.getId(),        
        item.getName(),
        price,               
        item.getDrift(),
        item.getVolatility()
    )
    user.addItem(copied_item)  # dem Nutzer das Item geben

    # Erfolgsnachricht
    return {
        "message": f"{user.getUsername()} bought item {item.getName()} from the market for {round(price, 2)} POOSE.",
        "balance": round(account.getBalance(), 2)
    }


# ==== CHAT ====

# Chatnachricht senden
@app.post("/globalchat/send/")
def send_global_message(message: GlobalMessageSend):  # erwartet Sender und Inhalt
    # Fehler falls Nutzer nicht gefunden
    if not market.getUser(message.sender):
        raise HTTPException(status_code=404, detail="User not found")

    # fügt die Nachricht + Daten der Chatnachrichten-Liste hinzu
    global_messages.append({
        "sender": message.sender,
        "content": message.content,
        "timestamp": datetime.utcnow()
    })

    # Erfolgsnachricht
    return {"message": "Message sent to global chat"}


# Chatverlauf abrufen
@app.get("/globalchat/history/", response_model=List[GlobalMessageResponse])  # erwartet Sender, Inhalt und datetime
def get_global_chat_history():
    return global_messages  # gibt alle Nachrichten in der Nachrichtenliste zurück







# ==== ITEMTYPEN & ID-GENERATOR ====

ITEM_TYPES = {
    1: {"name": "Gold",     "value": 1000.0, "drift": 0.002,  "volatility": 0.01},
    2: {"name": "Silber",   "value": 500.0,  "drift": 0.0015, "volatility": 0.02},
    3: {"name": "Diamant",  "value": 2000.0, "drift": 0.005,  "volatility": 0.06},
    4: {"name": "Rubin",    "value": 1200.0, "drift": 0.003,  "volatility": 0.05},
    5: {"name": "Smaragd",  "value": 1100.0, "drift": 0.004,  "volatility": 0.04},
    6: {"name": "Saphir",   "value": 300.0,  "drift": -0.001, "volatility": 0.03},
    7: {"name": "Amethyst", "value": 50.0,   "drift": 0.0005, "volatility": 0.02},
    8: {"name": "Bernstein","value": 80.0,   "drift": 0.0008, "volatility": 0.01},
    9: {"name": "Obsidian", "value": 700.0,  "drift": 0.006,  "volatility": 0.07},
    10: {"name": "Aquamarin", "value": 30.0, "drift": 0.0,    "volatility": 0.005},
}


# Dictionary mit aktuellen Preisen je Itemtyp
current_prices = {type_def["name"]: type_def["value"] for type_def in ITEM_TYPES.values()}





# ==== PREISAKTUALISIERUNG UND SERVERSTART ====


# gleiche Wertveränderung bei gleichen Itemtypen
def update_current_prices():
    # Preise aus den Item-Objekten neu berechnen
    for type_id, type_def in ITEM_TYPES.items():
        item = market.getItem(type_id)  # holt Item aus dict
        if item:
            current_prices[item.getName()] = item.getValue()  # aktuellen Marktwert holen



# Asynchrone Endlosschleife, die die Marktpreise regelmäßig aktualisiert und im Hintergrund läuft
async def price_update_loop():
    # läuft dauerhaft sobald  der Server startet
    while True:
        market.updateMarketPrices(DT)  # Führt zufällige Preisbewegungen durch, ruft Preisberechnung durch RandomWalk auf
        update_current_prices()  # Preise synchronisieren
        await asyncio.sleep(UPDATE_INTERVAL)              # Wartezeit bis zur nächsten Aktualisierung



# Wird beim Start des Servers einmal aufgerufen, sobald FastAPI bereit
@app.on_event("startup")
async def startup_event():
    # Für jeden Typ ein Item mit fixer ID anlegen
    for type_id, type_def in ITEM_TYPES.items():
        # alle Items aus der Itemliste durchlaufen  
        item = mb.Item(
           type_id,                       
           type_def["name"],              
           type_def["value"],             
           type_def["drift"],             
           type_def["volatility"]        
)

        market.addItem(item)  # ein Item pro Typ zum Markt hinzufügen

    asyncio.create_task(price_update_loop())  # Funktion zur Preisschwankung starten