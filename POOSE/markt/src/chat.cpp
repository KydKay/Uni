#include "chat.hpp"

Chat::Chat(const std::string& user1, const std::string& user2)
: user1_(user1), user2_(user2)
{}

std::string Chat::getUser1() const {
    return user1_;

}

std::string Chat::getUser2() const {
    return user2_;

}

void Chat::sendMessage(const std::string& sender, const std::string& content) {
    Message msg;
    msg.sender = sender;
    msg.content = content;
    msg.timestamp =
    std::time(nullptr);
    messages_.push_back(msg);
}

const std::vector<Message>&
Chat::getMessages() const {
    return messages_;
}
