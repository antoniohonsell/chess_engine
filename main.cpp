#include <iostream>
#include "chess_board.h"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    auto board = chess_board();
    board.print();

    return 0;
}