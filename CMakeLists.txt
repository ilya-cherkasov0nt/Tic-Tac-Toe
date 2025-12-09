cmake_minimum_required(VERSION 3.12)
project(TicTacToe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC OFF)
set(CMAKE_AUTORCC OFF)

find_package(Qt5 REQUIRED COMPONENTS Widgets Test)

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(TEST_DIR ${CMAKE_CURRENT_SOURCE_DIR}/tests)

include_directories(${SRC_DIR} ${TEST_DIR})

# ---- App ----
add_executable(TicTacToe
    ${SRC_DIR}/main.cpp
    ${SRC_DIR}/mainwindow.cpp
    ${SRC_DIR}/mainwindow.h
    ${SRC_DIR}/gamelogic.cpp
    ${SRC_DIR}/gamelogic.h
)
target_link_libraries(TicTacToe PRIVATE Qt5::Widgets)

add_executable(TicTacToeLogicTests
    ${TEST_DIR}/tst_gamelogic.cpp
    ${SRC_DIR}/gamelogic.cpp
    ${SRC_DIR}/gamelogic.h
)
target_include_directories(TicTacToeLogicTests PRIVATE ${SRC_DIR})
target_link_libraries(TicTacToeLogicTests PRIVATE Qt5::Test Qt5::Widgets)

add_executable(TicTacToeGuiTests
    ${TEST_DIR}/tst_gui.cpp
    ${SRC_DIR}/mainwindow.cpp
    ${SRC_DIR}/mainwindow.h
    ${SRC_DIR}/gamelogic.cpp
    ${SRC_DIR}/gamelogic.h
)
target_include_directories(TicTacToeGuiTests PRIVATE ${SRC_DIR})
target_link_libraries(TicTacToeGuiTests PRIVATE Qt5::Test Qt5::Widgets)

enable_testing()
add_test(NAME TicTacToeLogicTests COMMAND TicTacToeLogicTests)
add_test(NAME TicTacToeGuiTests   COMMAND TicTacToeGuiTests)
