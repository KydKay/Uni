#include <pybind11/pybind11.h>
#include <pybind11/stl.h>  // automatische Konvertierung zwischen STL-Typen und Python-Typen 
#include <BlackJack/BlackJack.hpp>

namespace py = pybind11;
using namespace blackjack;

// Verfügbarmachen der C++-Klassen mit Methoden für Python
PYBIND11_MODULE(blackjack_module, m) {   // definiert Python-Modul, das C++-Code enthält
    py::class_<Card>(m, "Card")
        .def("toString", &Card::toString)
        .def("getValue", &Card::getValue);

    py::enum_<Suit>(m, "Suit")
        .value("Hearts", Suit::Hearts)
        .value("Diamonds", Suit::Diamonds)
        .value("Clubs", Suit::Clubs)
        .value("Spades", Suit::Spades);

    py::enum_<Rank>(m, "Rank")
        .value("Two", Rank::Two)
        .value("Three", Rank::Three)
        .value("Four", Rank::Four)
        .value("Five", Rank::Five)
        .value("Six", Rank::Six)
        .value("Seven", Rank::Seven)
        .value("Eight", Rank::Eight)
        .value("Nine", Rank::Nine)
        .value("Ten", Rank::Ten)
        .value("Jack", Rank::Jack)
        .value("Queen", Rank::Queen)
        .value("King", Rank::King)
        .value("Ace", Rank::Ace);  
        
    py::class_<Deck>(m, "Deck")
        .def(py::init<>())
        .def("draw", &Deck::draw);

    py::class_<Player>(m, "Player")
        .def(py::init<std::string>())
        .def("addCard", &Player::addCard)
        .def("getScore", &Player::getScore)
        .def("isBusted", &Player::isBusted)
        .def("getName", &Player::getName)
        .def("handToString", &Player::handToString)
        .def("adjustChips", &Player::adjustChips)
        .def("getChips", &Player::getChips)
        .def("removeChips", &Player::removeChips)
        .def("getFirstCard", &Player::getFirstCard)     
        .def("getHandSize", &Player::getHandSize);

    py::class_<Game>(m, "Game")
        .def(py::init<>())
        .def("addPlayer", &Game::addPlayer)
        .def("startGame", &Game::startGame)
        .def("dealerPlay", &Game::dealerPlay)
        .def("playerMove", &Game::playerMove)
        .def("getState", &Game::getState)
        .def("getFullGameStatus", &Game::getFullGameStatus)
        .def("isFinished", &Game::isFinished)
        .def("getWinners", &Game::getWinners)
        .def("getPlayers", &Game::getPlayers)
        .def("getDealer", &Game::getDealer)
        .def("adjustPlayerChips", &Game::adjustPlayerChips);
}
