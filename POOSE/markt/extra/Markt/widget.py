# This Python file uses the following encoding: utf-8
import sys
import requests
from collections import Counter

from PySide6.QtWidgets import QApplication, QWidget, QLineEdit


BASE_URL = "http://127.0.0.1:8000"

# Important:
# You need to run the following command to generate the ui_form.py file
#     pyside6-uic form.ui -o ui_form.py, or
#     pyside2-uic form.ui -o ui_form.py
from ui_form import Ui_Widget

class Widget(QWidget):
    def __init__(self, parent=None):
        super().__init__(parent)
        self.ui = Ui_Widget()
        self.ui.setupUi(self)
        
        # Gibt beim Start vom Client aktuelle Preise aus
        response = requests.get(f"{BASE_URL}/items/")
        inventar = response.json()
        self.ui.list_dinge.clear()
        for item in inventar:
            item_name = item["name"]
            item_price = item["value"]
            self.ui.list_dinge.addItem(f"{item_name}: {item_price}")

        self.ui.button_register.clicked.connect(self.register)
        self.ui.button_login.clicked.connect(self.login)

        #Versteckt eingabe in diesem Feld
        self.ui.lineEdit_password.setEchoMode(QLineEdit.Password)

        self.ui.button_buy.clicked.connect(self.buy)
        self.ui.button_sell.clicked.connect(self.sell)
        self.ui.button_refresh.clicked.connect(self.refresh)
        self.ui.pushButton_send.clicked.connect(self.send)

    # Druckt was auf dem Terminal unten
    def drucken(self, text):
        self.ui.textEdit_terminal.append(text)

    # Registriert einen neuen User
    def register(self, checked):
        name = self.ui.lineEdit_name.text()
        password = self.ui.lineEdit_password.text()

        # Prüft ob Name- und Passwortfeld eine eingabe haben 
        if not any(char.isalpha() for char in name) and not any(char.isdigit() for char in name) or not any(char.isalpha() for char in password) and not any(char.isdigit() for char in password):
            return
        else:
            response = requests.post(f"{BASE_URL}/register/", json={"username": name, "password": password, "balance": 10000})
            if response.status_code == 400:
                self.drucken("Error: Username already taken!")
            else: 
                self.drucken(response.json()["message"])

    # Logt einen user ein
    def login(self, checked):

        # Macht die Variable 'name' global zugänglich
        global name
        name = self.ui.lineEdit_name.text()
        password = self.ui.lineEdit_password.text()
        response = requests.post(f"{BASE_URL}/login/", json={"username": name, "password": password})
        if response.status_code == 401:
            self.drucken("Error: Username or password wrong!")
        else: 
            self.drucken(response.json()["message"])
            self.ui.label_nameanzeigen.setText(f"Logedin as: {name}")

        # Druckt das Guthaben aus
        response = requests.get(f"{BASE_URL}/balance/{name}")
        geld = response.json()["balance"]
        self.ui.money.setText(f"Money: {geld}")
        
    # Kauft einen Gegenstand
    def buy(self, checked):

        # Index = augewähltes Item in der Liste
        index = self.ui.list_dinge.currentRow()

        # Id vom Item auf dem Server
        id = index + 1
        if id <= 0:
            return
        else:
            response = requests.post(f"{BASE_URL}/buy_from_market", json = {"username": name, "item_id": id})
            if response.status_code == 400:
                self.drucken("Not enought Money!")
            else:
                # Item an dem übergebenen Index
                item = self.ui.list_dinge.item(index)
                if item:
                    text = item.text()
                self.drucken(f"{name} has bought {text}")

            # Alle ausgaben refreshen
            self.refresh(None)

    # Gleiche wie Buy nur mit sell
    def sell(self, checked):
        index = self.ui.list_dinge.currentRow()
        id = index + 1
        if id <= 0:
            return
        else:
            response = requests.post(f"{BASE_URL}/sell_to_market", json = {"username": name, "item_id": id})
            if response.status_code == 400:
                self.drucken("User does not own this item!")
            else:
                item = self.ui.list_dinge.item(index)
                if item:
                    text = item.text()
                self.drucken(f"{name} has sold {text}")
            self.refresh(None)

    # Druckt das Inventar in eine Liste
    def zeige_inventar(self, name):
        response = requests.get(f"{BASE_URL}/inventory/{name}")
    
        if response.status_code != 200:
            print("Fehler beim Abrufen des Inventars:", response.status_code)
            return

        inventar = response.json() 

        # Zählt wie oft ein Item in der Json ist
        item_counts = Counter(item["name"] for item in inventar)
    
        self.ui.listWidget_inv.clear()

        # Druckt alle Items in der Json in eine Liste
        for item_name, anzahl in item_counts.items():
            self.ui.listWidget_inv.addItem(f"{item_name}: {anzahl}x")


    # Refreshed alles ausgaben
    def refresh(self, checked):

        # Preisausgabe
        response = requests.get(f"{BASE_URL}/items/")
        inventar = response.json()
        self.ui.list_dinge.clear()
        for item in inventar:
            item_name = item["name"]
            item_price = item["value"]
            self.ui.list_dinge.addItem(f"{item_name}: {item_price}")

        # Chat
        response = requests.get(f"{BASE_URL}/globalchat/history/")
        self.ui.textEdit_terminal_2.clear()
        chat_history = response.json()
        for message in chat_history:
            sender = message["sender"]
            content = message["content"]
            self.ui.textEdit_terminal_2.append(f"{sender}: {content}")

        # Inventar und Geld
        response = requests.get(f"{BASE_URL}/balance/{name}")
        geld = response.json()["balance"]
        self.ui.money.setText(f"Money: {geld}")
        self.zeige_inventar(name)


    # Sendet eine nachricht in den gloablen Chat
    def send(self, checked):
        message = self.ui.lineEdit_chat.text()

        # Prüft ob die Nachricht leer ist
        if not any(char.isalpha() for char in message) and not any(char.isdigit() for char in message):

            return
        else:
            response = requests.post(f"{BASE_URL}/globalchat/send/", json={"sender": name, "content": message })
            response = requests.get(f"{BASE_URL}/globalchat/history/")
            print(response.status_code, response.json())
            
            # Refreshed den Chat
            self.ui.textEdit_terminal_2.clear()

            # Printed den Chat ins Terminal 
            chat_history = response.json()
            for message in chat_history:
                sender = message["sender"]
                content = message["content"]
                self.ui.textEdit_terminal_2.append(f"{sender}: {content}")

        self.ui.lineEdit_chat.clear()



if __name__ == "__main__":
    app = QApplication(sys.argv)
    widget = Widget()
    widget.show()
    sys.exit(app.exec())
