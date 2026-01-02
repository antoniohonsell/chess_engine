//
// Created by alex on 30.11.25.
//

#ifndef INPUT_PARSES_H
#define INPUT_PARSES_H

#include <cstdint>
#include <vector>
#include <memory_resource>

class input_parses {
    public:

    explicit input_parses(const char * input_file);
    [[nodiscard]] std::pmr::vector<uint64_t> get_inputs() const noexcept;
    [[nodiscard]] std::pmr::vector<char> get_promotions() const noexcept;

    private:
    const char * input_file;
    std::pmr::vector<uint64_t> inputs;
    std::pmr::vector<char> promotions;

    void parse_inputs();
};



#endif //INPUT_PARSES_H
