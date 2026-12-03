#pragma once

#include <cstdint>

class Instruction;

// Стадии конвейера
enum class Stage {
    Fetch,
    Decode,
    Execute,
    Memory,
    Writeback
};

// Поддерживаемые команды
enum class Op {
    LOAD,
    STORE,
    ADD,
    SUB,
    JUMP,
    HALT
};

// Состояние команды внутри конвейера
struct Slot {
    const Instruction* instruction = nullptr;
    int pc = -1;
    int result = 0;
};

// Статистика работы процессора
struct Stats {
    std::uint64_t cycles = 0;
    std::uint64_t retired = 0;
    std::uint64_t stalls = 0;
    std::uint64_t flushed = 0;

    double ipc() const {
        return cycles == 0 ? 0.0 :
                   static_cast<double>(retired) / cycles;
    }
};
