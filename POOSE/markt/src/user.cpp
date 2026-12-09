#include "user.hpp"

// Neuer Konstruktor mit Account
User::User(const std::string& username, const std::string& password, double initialBalance)
    : username_(username), password_(password), account_(initialBalance) {}

std::string User::getUsername() const {
    return username_;
}

bool User::checkPassword(const std::string& pw) const {
    return pw == password_;
}

Account& User::getAccount() {
    return account_;
}

void User::addItem(const Item& item) {
    inventory_.push_back(item);
}

bool User::removeItem(int itemId) {
    for (auto it = inventory_.begin(); it != inventory_.end(); ++it) {
        if (it->getId() == itemId) {
            inventory_.erase(it);
            return true;
        }
    }
    return false; // Item nicht gefunden
}

const std::vector<Item>& User::getInventory() const {
    return inventory_;
}
