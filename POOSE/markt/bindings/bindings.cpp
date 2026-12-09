#include <pybind11/pybind11.h>
#include <pybind11/stl.h>  // für std::vector

#include "item.hpp"
#include "account.hpp"
#include "user.hpp"
#include "marketplace.hpp"
#include "chat.hpp"


namespace py = pybind11;

PYBIND11_MODULE(marktplatz, m) {
    m.doc() = "Pybind11-Bindings für den Handelsplatz";

    // === Item ===
    py::class_<Item>(m, "Item")
    .def(py::init<int, const std::string&, double, double, double>())
    .def("getId", &Item::getId)
    .def("getName", &Item::getName)
    .def("getValue", &Item::getValue)
    .def("setValue", &Item::setValue)
    .def("getDrift", &Item::getDrift)
    .def("getVolatility", &Item::getVolatility)
    .def("updateValue", &Item::updateValue);


    // === Account ===
    py::class_<Account>(m, "Account")
        .def(py::init<double>())
        .def("getBalance", &Account::getBalance)
        .def("deposit", &Account::deposit)
        .def("withdraw", &Account::withdraw);

    // === User ===
    py::class_<User>(m, "User")
        .def(py::init<const std::string&, const std::string&, double>())
        .def("getUsername", &User::getUsername)
        .def("checkPassword", &User::checkPassword)
        .def("getAccount", &User::getAccount, py::return_value_policy::reference)
        .def("addItem", &User::addItem)
        .def("removeItem", &User::removeItem)
        .def("getInventory", &User::getInventory, py::return_value_policy::reference);

    // === Marketplace ===
    py::class_<Marketplace>(m, "Marketplace")
        .def(py::init<>())
        .def("registerUser", &Marketplace::registerUser)
        .def("addItem", &Marketplace::addItem)
        .def("getUser", &Marketplace::getUser, py::return_value_policy::reference)
        .def("getItem", &Marketplace::getItem, py::return_value_policy::reference)
        .def("trade", &Marketplace::trade)
        .def("updateMarketPrices", &Marketplace::updateMarketPrices);
    // === Chat ===
    py::class_<Message>(m, "Message")
    .def_readonly("sender", &Message::sender)
    .def_readonly("content", &Message::content)
    .def_readonly("timestamp", &Message::timestamp);

py::class_<Chat>(m, "Chat")
    .def(py::init<const std::string&, const std::string&>())
    .def("getUser1", &Chat::getUser1)
    .def("getUser2", &Chat::getUser2)
    .def("sendMessage", &Chat::sendMessage)
    .def("getMessages", &Chat::getMessages, py::return_value_policy::reference);

}
