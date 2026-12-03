#pragma once

#include <array>

class Memory {
public:
    static constexpr int Size = 256;

    int read(int address) const;
    void write(int address, int value);
    void reset();

private:
    std::array<int, Size> cells_{};
};