#pragma once

#include <string>

/**
 * @brief Repräsentiert ein handelbares Gut im Marktplatz.
 * 
 * Jedes Item hat:
 * - eine eindeutige ID
 * - einen Namen
 * - einen aktuellen Marktwert
 * - einen Drift-Wert (langfristige Tendenz)
 * - eine Volatilität (Schwankungsbreite)
 */
class Item {
private:
    int id_;               // Eindeutige ID
    std::string name_;     // Name des Items
    double value_;         // Aktueller Wert in POOSE-Coins

    double drift_;         // Langfristige Tendenz µ
    double volatility_;    // Schwankungsbreite σ

public:
    /**
     * @brief Erstellt ein neues Item mit Drift und Volatilität.
     * @param id Eindeutige ID
     * @param name Name des Items
     * @param initialValue Startwert
     * @param drift Langfristiger Trend
     * @param volatility Schwankungsbreite
     */
    Item(int id, const std::string& name, double initialValue, double drift, double volatility);

    // Getter
    int getId() const;
    std::string getName() const;
    double getValue() const;

    double getDrift() const;
    double getVolatility() const;

    // Setter
    void setValue(double newValue);

    /**
     * @brief Aktualisiert den Wert mit gespeichertem Drift/Volatility.
     * @param dt Zeitschritt
     */
    void updateValue(double dt);
};
