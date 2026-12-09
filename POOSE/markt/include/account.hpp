#pragma once

/**
 * Repräsentiert ein Benutzerkonto.
 * 
 * Das Konto verwaltet den Kontostand in der Hauptwährung (POOSE-Coins).
 */
class Account {
private:
    double balance_;  // Kontostand

public:
    /**
     * Erstellt ein neues Konto mit Startguthaben.
     * @param initialBalance Startwert, z.B. 1000 POOSE-Coins
     */
    Account(double initialBalance);

    // Kontostand abfragen
    double getBalance() const;

    // Ein- und Auszahlen
    void deposit(double amount);
    bool withdraw(double amount);
};
