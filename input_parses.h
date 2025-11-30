//
// Created by alex on 30.11.25.
//

#ifndef INPUT_PARSES_H
#define INPUT_PARSES_H

#include <cstdint>
#include <vector>

class input_parses {
    public:

    explicit input_parses(const char * input_file);
    [[nodiscard]] std::pmr::vector<uint64_t> get_inputs() const;

    private:
    const char * input_file;
    std::pmr::vector<uint64_t> inputs;
    void parse_inputs();
};



#endif //INPUT_PARSES_H
