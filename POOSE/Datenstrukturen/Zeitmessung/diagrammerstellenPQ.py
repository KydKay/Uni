import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns

# CSV-Datei einlesen
df = pd.read_csv("benchmark_results.csv")  


# Stil für bessere Lesbarkeit
sns.set(style="whitegrid")  
# Gitternetzlinien auf weißem Hintergrund 

# Alle einzigartigen Operationen ausgeben
operations = df["Operation"].unique()
print(f"Gefundene Operationen: {operations}")  
# Es werden alle unterschiedlichen Werte in der Spalte "Operation" gesammelt und ausgegeben, dient der Überprüfung ob das Programm alles findet


# Diagramme pro Operation
for op in operations:
    # Daten für die aktuelle Operation filtern
    op_df = df[df["Operation"] == op]
    print(f"\nVerarbeite Operation: {op}")
    print(op_df.head())  
    # Ausgabe der ersten Zeilen der Daten als Absicherung, dass alles gefunden wird

    if not op_df.empty:
        plt.figure(figsize=(10, 6))  
        # neues Diagramm wird erzeugt mit definierter Größe (10 Zoll breit, 6 Zoll hoch)

        # Gruppieren der Daten: Mittelwert der Ausführungszeit pro Kombination aus Testgröße und Implementierung
        avg_times = op_df.groupby(["TestSize", "Implementation"])["TimeMicroseconds"].mean().reset_index()

        # Zeichnen eines Liniendiagramms, das die durchschnittliche Laufzeit gegenüber der Testgröße zeigt.
        sns.lineplot(
            data=avg_times, 
            x="TestSize", 
            y="TimeMicroseconds", 
            hue="Implementation", 
            marker="o"
        )

        # Titel und Achsenbeschriftungen für das Diagramm setzen
        plt.title(f"Laufzeitvergleich: {op}")
        plt.xlabel("Anzahl Elemente")
        plt.ylabel("Durchschnittliche Zeit (µs)")
        plt.legend(title="Implementierung")  # Legende mit Titel
        plt.tight_layout()  # Optimiert die Abstände im Plot automatisch

        # Speichern des Plots als PNG-Datei
        plt.savefig(f"plot_{op.lower()}.png")
        plt.close()  # Schließt das aktuelle Diagramm, um Speicher freizugeben und Überschneidungen zu vermeiden
    else:
        print(f"Keine Daten für die Operation: {op}")  
        # Falls keine Daten für die aktuelle Operation vorhanden sind, wird eine Info ausgegeben







