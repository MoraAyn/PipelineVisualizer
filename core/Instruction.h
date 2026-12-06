#pragma once

#include "Types.h"
#include "RegisterFile.h"
#include "Memory.h"

#include <string>
#include <vector>

class Instruction {
public:
    Op op;
    int a, b, c;
    std::string text;

    Instruction(Op op, int a = 0, int b = 0, int c = 0);
    virtual ~Instruction() = default;

    virtual void execute(Slot& slot, const RegisterFile& regs);
    virtual void memAccess(Slot& slot, Memory& memory);
    virtual void writeback(const Slot& slot, RegisterFile& regs);

    virtual std::vector<int> sources() const;
    virtual int dest() const;
};

class ArithmeticInstruction : public Instruction {
public:
    using Instruction::Instruction;

    void execute(Slot& slot, const RegisterFile& regs) override;
    void writeback(const Slot& slot, RegisterFile& regs) override;

    std::vector<int> sources() const override;
    int dest() const override;
};

class MemoryInstruction : public Instruction {
public:
    using Instruction::Instruction;

    void execute(Slot& slot, const RegisterFile& regs) override;
    void memAccess(Slot& slot, Memory& memory) override;
    void writeback(const Slot& slot, RegisterFile& regs) override;

    std::vector<int> sources() const override;
    int dest() const override;
};
