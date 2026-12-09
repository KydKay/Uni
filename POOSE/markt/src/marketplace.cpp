#include "marketplace.hpp"

// Nutzer registrieren
void Marketplace::registerUser(const User& user) {
    users_.push_back(user);
}

// Item hinzufügen
void Marketplace::addItem(const Item& item) {
    items_.push_back(item);
}

// Zeitschritt anwenden (Random Walk)
void Marketplace::updateMarketPrices(double dt) {
    for (auto& item : items_) {
        item.updateValue(dt);
    }
}

// User finden
User* Marketplace::getUser(const std::string& username) {
    for (auto& user : users_) {
        if (user.getUsername() == username) {
            return &user;
        }
    }
    return nullptr;
}

// Item finden
Item* Marketplace::getItem(int itemId) {
    for (auto& item : items_) {
        if (item.getId() == itemId) {
            return &item;
        }
    }
    return nullptr;
}

// Handel durchführen
bool Marketplace::trade(const std::string& buyerName, const std::string& sellerName, int itemId, double price) {
    User* buyer = getUser(buyerName);
    User* seller = getUser(sellerName);
    if (!buyer || !seller) return false;

    // Überprüfe, ob Verkäufer das Item besitzt
    bool hasItem = false;
    for (const auto& item : seller->getInventory()) {
        if (item.getId() == itemId) {
            hasItem = true;
            break;
        }
    }
    if (!hasItem) return false;

    // Prüfe Guthaben
    if (!buyer->getAccount().withdraw(price)) return false;

    // Verkäufer bekommt Geld
    seller->getAccount().deposit(price);

    // Item transferieren
    if (!seller->removeItem(itemId)) {
        // Rückabwicklung
        buyer->getAccount().deposit(price);
        seller->getAccount().withdraw(price);
        return false;
    }

    Item* tradedItem = getItem(itemId);
    if (tradedItem) {
        buyer->addItem(*tradedItem);
    }

    return true;
}
