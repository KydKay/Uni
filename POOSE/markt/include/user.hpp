#pragma once

#include <string>
#include <vector>
#include "item.hpp"
#include "account.hpp"

/**
 Repräsentiert einen Benutzer mit Konto und Inventar.
 */
class User {
private:
    std::string username_;
    std::string password_;
    Account account_;              // Jeder User hat sein eigenes Konto
    std::vector<Item> inventory_;  // Vorrat

public:
    /**
     * @brief Erstellt einen neuen User mit Startguthaben.
     */
    User(const std::string& username, const std::string& password, double initialBalance);

    std::string getUsername() const;
    bool checkPassword(const std::string& pw) const;

    Account& getAccount();

    void addItem(const Item& item);
    bool removeItem(int itemId);  // Neu: Item aus Vorrat entfernen
    const std::vector<Item>& getInventory() const;
};
