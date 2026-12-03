#pragma once

#include "Types.h"
#include <string>
#include <vector>

class RegisterFile;
class Memory;

// Абстрактный класс команды процессора
class Instruction {
public:
    virtual ~Instruction() = default;

    virtual Op op() const = 0;
    virtual std::string text() const = 0;

    virtual std::vector<int> sources() const;
    virtual int dest() const;

    virtual void execute(
        Slot& slot, const RegisterFile& regs) const;

    virtual void memAccess(
        Slot& slot, Memory& memory) const;

    virtual void writeback(
        const Slot& slot, RegisterFile& regs) const;
};

// Загрузка значения из памяти
class Load : public Instruction {
public:
    Load(int rd, int address);

    Op op() const override;
    std::string text() const override;
    int dest() const override;

    void memAccess(
        Slot& slot, Memory& memory) const override;

    void writeback(
        const Slot& slot, RegisterFile& regs) const override;

private:
    int rd_;
    int address_;
};

// Сохранение значения в память
class Store : public Instruction {
public:
    Store(int rs, int address);

    Op op() const override;
    std::string text() const override;
    std::vector<int> sources() const override;

    void execute(
        Slot& slot, const RegisterFile& regs) const override;

    void memAccess(
        Slot& slot, Memory& memory) const override;

private:
    int rs_;
    int address_;
};

// Сложение
class Add : public Instruction {
public:
    Add(int rd, int r1, int r2);

    Op op() const override;
    std::string text() const override;
    std::vector<int> sources() const override;
    int dest() const override;

    void execute(
        Slot& slot, const RegisterFile& regs) const override;

    void writeback(
        const Slot& slot, RegisterFile& regs) const override;

private:
    int rd_;
    int r1_;
    int r2_;
};

// Вычитание
class Sub : public Instruction {
public:
    Sub(int rd, int r1, int r2);

    Op op() const override;
    std::string text() const override;
    std::vector<int> sources() const override;
    int dest() const override;

    void execute(
        Slot& slot, const RegisterFile& regs) const override;

    void writeback(
        const Slot& slot, RegisterFile& regs) const override;

private:
    int rd_;
    int r1_;
    int r2_;
};

// Безусловный переход
class Jump : public Instruction {
public:
    explicit Jump(int target);

    Op op() const override;
    std::string text() const override;

    void execute(
        Slot& slot, const RegisterFile& regs) const override;

private:
    int target_;
};

// Завершение программы
class Halt : public Instruction {
public:
    Op op() const override;
    std::string text() const override;
};
