cmake_minimum_required(VERSION 3.25)

project(chess_engine)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native -funroll-loops -Wall -Wextra")

add_executable(chess_engine main.cpp
        chess_board.cpp
        chess_board.cpp
        chess_board.h
        chess_piece.cpp
        chess_piece.h
        input_parses.cpp
        input_parses.h
        enumSquare.cpp
        enumSquare.h
        printing.cpp
        printing.h
        constants_generator.cpp
        constants_generator.h
        tables.h
        eval-fun/min_max.h
        eval-fun/min_max.cpp
        eval-fun/static_eval.h
        eval-fun/static_eval.cpp
        eval-fun/search_time.h
        eval-fun/psqt.h
        eval-fun/psqt.cpp
        eval-fun/pawn_eval.h
        eval-fun/pawn_eval.cpp
        eval-fun/mobility_eval.h
        eval-fun/mobility_eval.cpp
)
