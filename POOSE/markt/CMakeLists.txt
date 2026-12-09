cmake_minimum_required(VERSION 3.10)
project(Marktplatz LANGUAGES CXX)

# C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Includes
include_directories(include)

# === Core Executables ===
add_executable(item_test
    examples/item_test.cpp
    src/item.cpp
)

add_executable(user_test
    examples/user_test.cpp
    src/user.cpp
    src/account.cpp   # Brauchst du wegen User->Account
    src/item.cpp
)

add_executable(account_test
    examples/account_test.cpp
    src/account.cpp
)

add_executable(marketplace_test
    examples/marketplace_test.cpp
    src/marketplace.cpp
    src/user.cpp
    src/account.cpp
    src/item.cpp
)

# === Pybind11 Submodule ===
add_subdirectory(extern/pybind11)

# === Pybind11 Module ===
pybind11_add_module(marktplatz
    bindings/bindings.cpp
    src/marketplace.cpp
    src/user.cpp
    src/account.cpp
    src/item.cpp
    src/chat.cpp
)

target_include_directories(marktplatz PRIVATE include)

add_executable(chat_test
    examples/chat_test.cpp
    src/chat.cpp
)

target_include_directories(chat_test PRIVATE include)

target_include_directories(item_test PRIVATE include)



# Server Modul in Server kopieren
# Zielverzeichnis definieren (z. B. in deinem Projekt: server/)
set(SERVER_DIR ${CMAKE_SOURCE_DIR}/server)

# Stelle sicher, dass das Verzeichnis existiert
file(MAKE_DIRECTORY ${SERVER_DIR})

# Nach dem Bauen von marktplatz → kopieren in server/
add_custom_command(TARGET marktplatz POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:marktplatz> ${SERVER_DIR}
    COMMENT ">>> Kopiere marktplatz Modul in ${SERVER_DIR}"
)
