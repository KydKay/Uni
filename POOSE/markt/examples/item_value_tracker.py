import asyncio
import httpx
from datetime import datetime

BASE_URL = "http://127.0.0.1:8000"
INTERVAL = 2  # Sekunden
RUN_DURATION = 20  # Gesamtzeit der Demo in Sekunden

async def fetch_item_values(client):
    response = await client.get("/items/")
    response.raise_for_status()
    return response.json()

async def track_item_values():
    async with httpx.AsyncClient(base_url=BASE_URL) as client:
        print("📈 Starte Item-Wert-Tracker...\n")
        start_time = datetime.now()
        item_history = {}

        while (datetime.now() - start_time).total_seconds() < RUN_DURATION:
            items = await fetch_item_values(client)
            timestamp = datetime.now().strftime("%H:%M:%S")

            print(f"\n⏰ {timestamp} - Aktuelle Item-Werte:")
            for item in items:
                item_id = item['id']
                name = item['name']
                value = item['value']

                # Historie speichern
                if item_id not in item_history:
                    item_history[item_id] = []
                item_history[item_id].append((timestamp, value))

                print(f"  - {name} (ID {item_id}): {value} POOSE")

            await asyncio.sleep(INTERVAL)

        print("\n✅ Demo abgeschlossen. Historie:")
        for item_id, history in item_history.items():
            print(f"\n🧾 Item ID {item_id}:")
            for timestamp, value in history:
                print(f"  {timestamp}: {value} POOSE")

if __name__ == "__main__":
    asyncio.run(track_item_values())
