#include "Cpu.h"
#include <utility>

namespace {
const int IF = 0;
const int ID = 1;
const int EX = 2;
const int MEM = 3;
const int WB = 4;
}

void Cpu::load(Program program) {
    pipeline_.fill(Slot{});

    program_ = std::move(program);
    loaded_ = true;

    reset();
}

void Cpu::reset() {
    registers_.reset();
    memory_ = program_.initialMemory;

    pipeline_.fill(Slot{});
    stats_ = Stats{};

    pc_ = 0;
    fetchStopped_ = false;
}

// Проверяем, не ждёт ли команда результат другой команды
bool Cpu::hasHazard() const {
    auto* cmd = pipeline_[ID].instruction;

    if (!cmd)
        return false;

    for (int source : cmd->sources()) {
        for (int i = EX; i <= MEM; i++) {
            auto* previous = pipeline_[i].instruction;

            if (previous && previous->dest() == source)
                return true;
        }
    }

    return false;
}

// Один такт процессора
void Cpu::step() {
    if (isFinished())
        return;

    stats_.cycles++;

    bool stall = hasHazard();

    // Writeback
    pipeline_[WB] = pipeline_[MEM];

    if (pipeline_[WB].instruction) {
        pipeline_[WB].instruction->writeback(
            pipeline_[WB], registers_);

        stats_.retired++;
    }

    // Memory
    pipeline_[MEM] = pipeline_[EX];

    if (pipeline_[MEM].instruction) {
        pipeline_[MEM].instruction->memAccess(
            pipeline_[MEM], memory_);
    }

    // Если есть конфликт, останавливаем IF и ID
    if (stall) {
        pipeline_[EX] = Slot{};
        stats_.stalls++;
        return;
    }

    // Execute
    pipeline_[EX] = pipeline_[ID];

    if (pipeline_[EX].instruction) {
        auto* cmd = pipeline_[EX].instruction;

        cmd->execute(pipeline_[EX], registers_);

        // Переход или остановка программы
        if (cmd->op == Op::JUMP || cmd->op == Op::HALT) {
            if (cmd->op == Op::JUMP) {
                pc_ = cmd->a;
                fetchStopped_ = false;
            }
            else {
                fetchStopped_ = true;
            }

            // ID уже перешла в EX.
            // Удаляем только младшую команду в IF.
            if (pipeline_[IF].instruction)
                stats_.flushed++;

            pipeline_[ID] = Slot{};
            pipeline_[IF] = Slot{};

            return;
        }
    }

    // Decode
    pipeline_[ID] = pipeline_[IF];

    // Fetch
    pipeline_[IF] = Slot{};

    if (!fetchStopped_ &&
        pc_ < static_cast<int>(program_.instructions.size())) {

        pipeline_[IF].instruction =
            program_.instructions[pc_].get();

        pipeline_[IF].pc = pc_;

        pc_++;
    }
}

bool Cpu::isFinished() const {
    if (!loaded_)
        return true;

    if (!fetchStopped_ &&
        pc_ < static_cast<int>(program_.instructions.size()))
        return false;

    for (int i = IF; i <= MEM; i++) {
        if (pipeline_[i].instruction)
            return false;
    }

    return true;
}

bool Cpu::isLoaded() const {
    return loaded_;
}

const RegisterFile& Cpu::registers() const {
    return registers_;
}

const Memory& Cpu::memory() const {
    return memory_;
}

const Stats& Cpu::stats() const {
    return stats_;
}

const std::array<Slot, Cpu::StageCount>& Cpu::pipeline() const {
    return pipeline_;
}

int Cpu::pc() const {
    return pc_;
}
