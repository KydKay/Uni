#----------------------------------------------#
#-----Konfiguration des Buildsystems CMake-----#
#----------------------------------------------#

# Minimale Version des Buildsystems
cmake_minimum_required(VERSION 3.16)
# Name des Projekts
project(ProjectAlpha)

#----------------------------------------------#
#-------------------Optionen-------------------#
#----------------------------------------------#

# Setzte verwendeten C++-Standard auf C++20
set(CMAKE_CXX_STANDARD 20)
# Optional: Baue mit Debugsymbolen / Optimierung
set(CMAKE_BUILD_TYPE Debug)
# set(CMAKE_BUILD_TYPE Release)
# Optional: Prüfe alle Targets auf Speicherlecks
# add_compile_options(-fsanitize=address)
# add_link_options(-fsanitize=address)

# Füge Includeverzeichnisse hinzu
include_directories(include)
include_directories(external)

#----------------------------------------------#
#----------Download and use GoogleTest---------#
#----------------------------------------------#

# Use CMakes FetchContent
include(FetchContent)
# Workaround for CMake >= 3.24
# Avoid warning about DOWNLOAD_EXTRACT_TIMESTAMP
if (CMAKE_VERSION VERSION_GREATER_EQUAL "3.24.0")
  cmake_policy(SET CMP0135 NEW)
endif()

# Download GoogleTest (we use version 1.15.2)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/b514bdc898e2951020cbdca1304b75f5950d1f59.zip
)
# Workaround for Windows:
# Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

# GoogleTest soll nur lokal, in diesem Projekt verwendet werden.
option(INSTALL_GTEST "Enable installation of googletest." OFF)

# Include CMake configuration of GoogleTest
FetchContent_MakeAvailable(googletest)
include(GoogleTest)

# Enable GoogleTest
enable_testing()

#----------------------------------------------#
#---------------Erzeuge Projekt----------------#
#----------------------------------------------#

# Legt die Variable SRC_FILES an, die alle
# .cpp-Dateien des Projekts benennt,
# die in Verzeichnis src/ liegen.
file(GLOB SRC_FILES
  ${PROJECT_SOURCE_DIR}/src/*.cpp)

# Baue das Programm 'demo1' aus den Quellen
# examples/demo1.cpp und allen Quelldateien in
# SRC_FILES (also alle im Verzeichnis src/)
add_executable(demo_doublylinkedlist
  examples/demo_doublylinkedlist.cpp
  ${SRC_FILES}
)

add_executable(list_demo
  examples/list_demo.cpp
  ${SRC_FILES}
)

add_executable(menge_demo
  examples/menge_demo.cpp
  ${SRC_FILES}
)

add_executable(benchmark_stack_queue
  examples/benchmark_stack_queue.cpp
  ${SRC_FILES}
)

add_executable(demo_priorityqueue
  examples/demo_priorityqueue.cpp
  ${SRC_FILES}
)

add_executable(demo_stack_queue
  examples/demo_stack_queue.cpp
  ${SRC_FILES}
)

#----------------------------------------------#
#-------------Erzeuge Testprogramme------------#
#----------------------------------------------#

add_executable(demo_doublylinkedlist_test tests/demo_doublylinkedlist_test.cpp ${SRC_FILES})
target_link_libraries(demo_doublylinkedlist_test GTest::gtest_main)
gtest_discover_tests(demo_doublylinkedlist_test)

add_executable(demo_list_test tests/demo_list_test.cpp ${SRC_FILES})
target_link_libraries(demo_list_test GTest::gtest_main)
gtest_discover_tests(demo_list_test)

add_executable(demo_hashende_menge_test tests/demo_hashende_menge_test.cpp ${SRC_FILES})
target_link_libraries(demo_hashende_menge_test GTest::gtest_main)
gtest_discover_tests(demo_hashende_menge_test)

add_executable(demo_priorityqueue_test tests/demo_priorityqueue_test.cpp ${SRC_FILES})
target_link_libraries(demo_priorityqueue_test GTest::gtest_main)
gtest_discover_tests(demo_priorityqueue_test)

add_executable(test_iterator_queue tests/test_iterator_queue.cpp ${SRC_FILES})
target_link_libraries(test_iterator_queue GTest::gtest_main)
gtest_discover_tests(test_iterator_queue)

add_executable(test_iterator_stack tests/test_iterator_stack.cpp ${SRC_FILES})
target_link_libraries(test_iterator_stack GTest::gtest_main)
gtest_discover_tests(test_iterator_stack)

add_executable(test_stack_queue tests/test_stack_queue.cpp ${SRC_FILES})
target_link_libraries(test_stack_queue GTest::gtest_main)
gtest_discover_tests(test_stack_queue)

# Beispielprogramm (kein Test)
add_executable(run_example examples/demo_stack_queue.cpp)
add_executable(run_benchmark examples/benchmark_stack_queue.cpp)

#----------------------------------------------#
#-------------Ende der Konfiguration-----------#
#----------------------------------------------#
