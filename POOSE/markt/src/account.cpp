#include "account.hpp"

// Konstruktor
Account::Account(double initialBalance)
    : balance_(initialBalance) {}

// Kontostand abfragen
double Account::getBalance() const {
    return balance_;
}

// Einzahlen
void Account::deposit(double amount) {
    if (amount > 0) {
        balance_ += amount;
    }
}

// Auszahlen: false wenn zu wenig Geld
bool Account::withdraw(double amount) {
    if (amount > 0 && amount <= balance_) {
        balance_ -= amount;
        return true;
    }
    return false;
}
