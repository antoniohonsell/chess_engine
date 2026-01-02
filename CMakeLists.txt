cmake_minimum_required(VERSION 3.25)

project(chess_engine)

set(CMAKE_CXX_STANDARD 26)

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
        eval-fun-Antonio/min_max.h
        eval-fun-Antonio/min_max.cpp
        eval-fun-Antonio/static_eval.h
        eval-fun-Antonio/static_eval.cpp
)
