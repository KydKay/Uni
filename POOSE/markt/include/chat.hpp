#pragma once
#include <vector>
#include <string>
#include <ctime>

struct Message
{
    std::string sender;  //Usernames des Senders
    std::string content; //Inhalt
    std::time_t timestamp; //Zeitstempel
};

class Chat {
    private:
    std::string user1_;
    std::string user2_;
    std::vector <Message> messages_;

    public:
    Chat(const std::string& user1, const std::string& user2);
    std::string getUser1() const;
    std::string getUser2() const;

    void sendMessage(const std::string& sender, const std::string& content);
    const std::vector <Message>& getMessages() const;

};

