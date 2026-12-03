#pragma once

#include <array>

class RegisterFile {
public:
    static constexpr int Count = 8;

    int read(int index) const;
    void write(int index, int value);
    void reset();

private:
    std::array<int, Count> registers_{};
};