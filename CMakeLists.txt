cmake_minimum_required(VERSION 3.20)
project(chess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(core
    core/board.cpp
    core/movegen.cpp
    core/notation.cpp
    core/engine/eval.cpp
    core/players/human_player.cpp
    core/players/random_bot.cpp
    core/players/greedy_bot.cpp
    core/players/alphabeta_bot.cpp
)
target_include_directories(core PUBLIC core)

add_executable(chess app/main.cpp)
target_link_libraries(chess PRIVATE core)

add_executable(uci uci/main.cpp)
target_link_libraries(uci PRIVATE core)

add_executable(perft tests/perft.cpp)
target_link_libraries(perft PRIVATE core)

add_executable(tests
    tests/test_main.cpp
    tests/board_tests.cpp
    tests/movegen_tests.cpp
    tests/eval_tests.cpp
)
target_link_libraries(tests PRIVATE core)

#add_executable(board_tests tests/board_tests.cpp)
#target_link_libraries(board_tests PRIVATE core)

#add_executable(movegen_tests tests/movegen_tests.cpp)
#target_link_libraries(movegen_tests PRIVATE core)