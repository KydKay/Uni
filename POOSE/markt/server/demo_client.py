import asyncio
import httpx
import marktplatz as mb  # Nur wenn du direkten Zugriff auf das Backend brauchst

async def demo():
    async with httpx.AsyncClient(base_url="http://127.0.0.1:8000") as client:
        # User registrieren
        r = await client.post("/register/", json={"username": "alice", "password": "pw123", "balance": 1000})
        print("Register Alice:", r.json())

        r = await client.post("/register/", json={"username": "bob", "password": "pw456", "balance": 500})
        print("Register Bob:", r.json())

        # Item hinzufügen
        r = await client.post("/add_item/", json={"id": 1, "name": "Gold", "value": 100})
        print("Add Item:", r.json())

        # Item manuell Alice hinzufügen (API für Item-zuweisen fehlt, daher hier direkt über Backend)
        # Achtung: Der Demo-Client hat das Marketplace-Objekt im Server nicht.  
        # Deshalb kannst du entweder ein neues Item zu Alice über eine API machen oder das Backend entsprechend erweitern.
        # Hier nur eine Idee, falls du API erweiterst.

        # Inventar Alice abfragen (wird leer sein, wenn keine API, die Item direkt zuweist)
        r = await client.get("/inventory/alice")
        print("Alice inventory:", r.json())

        # Beispiel: Trade (funktioniert nur wenn Alice Items hat)
        # r = await client.post("/trade/", json={"buyer": "bob", "seller": "alice", "item_id": 1, "price": 90})
        # print("Trade Gold Alice->Bob:", r.json())

        # Kontostände abfragen
        r = await client.get("/balance/alice")
        print("Alice balance:", r.json())

        r = await client.get("/balance/bob")
        print("Bob balance:", r.json())

        # Alle Items abfragen
        r = await client.get("/items/")
        print("All items:", r.json())

if __name__ == "__main__":
    asyncio.run(demo())
