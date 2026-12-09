#pragma once

#include <vector>
#include <string>
#include "user.hpp"
#include "item.hpp"

/**
 * @brief Repräsentiert den Marktplatz.
 */
class Marketplace {
private:
    std::vector<User> users_;
    std::vector<Item> items_;

public:
    /**
     * @brief Nutzer registrieren
     */
    void registerUser(const User& user);

    /**
     * @brief Neues Item dem Marktplatz hinzufügen
     */
    void addItem(const Item& item);

    /**
     * @brief Wertentwicklung aller Items simulieren (Random Walk)
     * @param dt Zeitschritt
     */
    void updateMarketPrices(double dt);

    /**
     * @brief Handel durchführen: Käufer kauft von Verkäufer ein Item
     */
    bool trade(const std::string& buyerName, const std::string& sellerName, int itemId, double price);

    // Zugriff
    User* getUser(const std::string& username);
    Item* getItem(int itemId);
};
