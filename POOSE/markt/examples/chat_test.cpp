#include "chat.hpp"
#include <iostream>

int main() {
    Chat chat("Max", "Lena");

    chat.sendMessage("Max", "Hi Lena, ich möchte die PS5 kaufen!");
    chat.sendMessage("Lena", " Hi Max, Preis ist 499.99 POOSE-Coins.");

    for (const auto& msg : chat.getMessages()) {
        std::cout << "[" << msg.sender << "]" << msg.content << " @ " <<
        std::asctime(std::localtime(&msg.timestamp));
    
    }
    return 0;
}