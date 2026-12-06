#include "Instruction.h"
#include <limits>
#include <stdexcept>

Instruction::Instruction(Op op, int a, int b, int c) {
    this->op = op;
    this->a = a;
    this->b = b;
    this->c = c;
}

// Действия по умолчанию
void Instruction::execute(Slot&, const RegisterFile&) {}
void Instruction::memAccess(Slot&, Memory&) {}
void Instruction::writeback(const Slot&, RegisterFile&) {}

std::vector<int> Instruction::sources() const {
    return {};
}

int Instruction::dest() const {
    return -1;
}

// ===== Арифметические команды =====

void ArithmeticInstruction::execute(
    Slot& slot, const RegisterFile& regs) {

    long long x = regs.read(b);
    long long y = regs.read(c);

    long long result;

    if (op == Op::ADD)
        result = x + y;
    else
        result = x - y;

    if (result > std::numeric_limits<int>::max() ||
        result < std::numeric_limits<int>::min())
        throw std::runtime_error("Arithmetic overflow");

    slot.result = static_cast<int>(result);
}

void ArithmeticInstruction::writeback(
    const Slot& slot, RegisterFile& regs) {

    regs.write(a, slot.result);
}

std::vector<int> ArithmeticInstruction::sources() const {
    return {b, c};
}

int ArithmeticInstruction::dest() const {
    return a;
}

// ===== Команды работы с памятью =====

void MemoryInstruction::execute(
    Slot& slot, const RegisterFile& regs) {

    if (op == Op::STORE)
        slot.result = regs.read(a);
}

void MemoryInstruction::memAccess(
    Slot& slot, Memory& memory) {

    if (op == Op::LOAD)
        slot.result = memory.read(b);
    else
        memory.write(b, slot.result);
}

void MemoryInstruction::writeback(
    const Slot& slot, RegisterFile& regs) {

    if (op == Op::LOAD)
        regs.write(a, slot.result);
}

std::vector<int> MemoryInstruction::sources() const {
    if (op == Op::STORE)
        return {a};

    return {};
}

int MemoryInstruction::dest() const {
    if (op == Op::LOAD)
        return a;

    return -1;
}
