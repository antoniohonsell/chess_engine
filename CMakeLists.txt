cmake_minimum_required(VERSION 3.31)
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
        printing.h)
