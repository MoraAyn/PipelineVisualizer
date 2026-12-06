#pragma once

#include "Instruction.h"

#include <memory>
#include <vector>
#include <istream>

struct Program {
    std::vector<std::unique_ptr<Instruction>> instructions;
    Memory initialMemory;
};

class ProgramLoader {
public:
    static Program load(std::istream& input);
};
