#include "Instruction.h"
#include "RegisterFile.h"
#include "Memory.h"

#include <limits>
#include <stdexcept>

// Проверка результата арифметической операции
static int checkedResult(long long value) {
    if (value < std::numeric_limits<int>::min() ||
        value > std::numeric_limits<int>::max()) {
        throw std::overflow_error("Arithmetic overflow");
    }

    return static_cast<int>(value);
}

// ===== Instruction =====

std::vector<int> Instruction::sources() const {
    return {};
}

int Instruction::dest() const {
    return -1;
}

void Instruction::execute(
    Slot&, const RegisterFile&) const {}

void Instruction::memAccess(
    Slot&, Memory&) const {}

void Instruction::writeback(
    const Slot&, RegisterFile&) const {}

// ===== LOAD =====

Load::Load(int rd, int address)
    : rd_(rd), address_(address) {}

Op Load::op() const {
    return Op::LOAD;
}

std::string Load::text() const {
    return "LOAD R" + std::to_string(rd_) +
           ", " + std::to_string(address_);
}

int Load::dest() const {
    return rd_;
}

void Load::memAccess(
    Slot& slot, Memory& memory) const {
    slot.result = memory.read(address_);
}

void Load::writeback(
    const Slot& slot, RegisterFile& regs) const {
    regs.write(rd_, slot.result);
}

// ===== STORE =====

Store::Store(int rs, int address)
    : rs_(rs), address_(address) {}

Op Store::op() const {
    return Op::STORE;
}

std::string Store::text() const {
    return "STORE R" + std::to_string(rs_) +
           ", " + std::to_string(address_);
}

std::vector<int> Store::sources() const {
    return {rs_};
}

void Store::execute(
    Slot& slot, const RegisterFile& regs) const {
    slot.result = regs.read(rs_);
}

void Store::memAccess(
    Slot& slot, Memory& memory) const {
    memory.write(address_, slot.result);
}

// ===== ADD =====

Add::Add(int rd, int r1, int r2)
    : rd_(rd), r1_(r1), r2_(r2) {}

Op Add::op() const {
    return Op::ADD;
}

std::string Add::text() const {
    return "ADD R" + std::to_string(rd_) +
           ", R" + std::to_string(r1_) +
           ", R" + std::to_string(r2_);
}

std::vector<int> Add::sources() const {
    return {r1_, r2_};
}

int Add::dest() const {
    return rd_;
}

void Add::execute(
    Slot& slot, const RegisterFile& regs) const {
    slot.result = checkedResult(
        static_cast<long long>(regs.read(r1_)) +
        regs.read(r2_));
}

void Add::writeback(
    const Slot& slot, RegisterFile& regs) const {
    regs.write(rd_, slot.result);
}

// ===== SUB =====

Sub::Sub(int rd, int r1, int r2)
    : rd_(rd), r1_(r1), r2_(r2) {}

Op Sub::op() const {
    return Op::SUB;
}

std::string Sub::text() const {
    return "SUB R" + std::to_string(rd_) +
           ", R" + std::to_string(r1_) +
           ", R" + std::to_string(r2_);
}

std::vector<int> Sub::sources() const {
    return {r1_, r2_};
}

int Sub::dest() const {
    return rd_;
}

void Sub::execute(
    Slot& slot, const RegisterFile& regs) const {
    slot.result = checkedResult(
        static_cast<long long>(regs.read(r1_)) -
        regs.read(r2_));
}

void Sub::writeback(
    const Slot& slot, RegisterFile& regs) const {
    regs.write(rd_, slot.result);
}

// ===== JUMP =====

Jump::Jump(int target)
    : target_(target) {}

Op Jump::op() const {
    return Op::JUMP;
}

std::string Jump::text() const {
    return "JUMP " + std::to_string(target_);
}

void Jump::execute(
    Slot& slot, const RegisterFile&) const {
    slot.result = target_;
}

// ===== HALT =====

Op Halt::op() const {
    return Op::HALT;
}

std::string Halt::text() const {
    return "HALT";
}