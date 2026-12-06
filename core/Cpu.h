#pragma once

#include "Types.h"
#include "ProgramLoader.h"

#include <array>

class Cpu {
public:
    static constexpr int StageCount = 5;

    void load(Program program);
    void reset();
    void step();

    bool isFinished() const;
    bool isLoaded() const;

    const RegisterFile& registers() const;
    const Memory& memory() const;
    const Stats& stats() const;
    const std::array<Slot, StageCount>& pipeline() const;

    int pc() const;

private:
    Program program_;

    RegisterFile registers_;
    Memory memory_;
    Stats stats_;

    std::array<Slot, StageCount> pipeline_{};

    int pc_ = 0;
    bool loaded_ = false;
    bool fetchStopped_ = false;

    bool hasHazard() const;
};
