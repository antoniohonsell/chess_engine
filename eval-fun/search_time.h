//
// Created by Antonio2 on 09/01/26.
//

#ifndef CHESS_ENGINE_SEARCH_TIME_H
#define CHESS_ENGINE_SEARCH_TIME_H

#include <exception>
#include <chrono>


struct SearchTimeout : std::exception {
    const char* what() const noexcept override { return "Search timed out"; }
};

struct SearchLimits {
    std::chrono::steady_clock::time_point deadline;
    uint64_t nodes = 0;
    uint64_t check_mask = 2047; // check every 2048 nodes
};

inline void check_time(SearchLimits& lim) {
    // amortize the time check cost
    if ((++lim.nodes & lim.check_mask) == 0) {
        if(std::chrono::steady_clock::now() >= lim.deadline) {
            throw SearchTimeout{};
        }
    }
}

#endif //CHESS_ENGINE_SEARCH_TIME_H