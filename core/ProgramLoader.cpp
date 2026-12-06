#include "ProgramLoader.h"

#include <sstream>
#include <stdexcept>
#include <utility>

// Получение номера регистра из строки R0-R7
static int regNumber(const std::string& reg) {
    if (reg.size() != 2 || reg[0] != 'R' ||
        reg[1] < '0' || reg[1] > '7')
        throw std::runtime_error("Invalid register");

    return reg[1] - '0';
}

// Проверка адреса памяти
static void checkAddress(int address) {
    if (address < 0 || address >= Memory::Size)
        throw std::runtime_error("Invalid address");
}

// Чтение запятой между операндами
static void readComma(std::istream& input) {
    char comma;

    if (!(input >> comma) || comma != ',')
        throw std::runtime_error("Expected comma");
}

// Чтение регистра
static int readRegister(std::istream& input) {
    char letter, number;

    if (!(input >> letter >> number))
        throw std::runtime_error("Expected register");

    return regNumber(std::string{letter, number});
}

Program ProgramLoader::load(std::istream& input) {
    Program program;

    std::string line;
    std::string section;
    int lineNumber = 0;

    while (std::getline(input, line)) {
        lineNumber++;

        // Удаляем комментарии
        line = line.substr(0, line.find_first_of("#;"));

        std::istringstream stream(line);
        std::string word;

        if (!(stream >> word))
            continue;

        if (word == ".data" || word == ".code") {
            section = word;
            continue;
        }

        try {
            if (section == ".data") {
                std::istringstream data(line);
                int address, value;
                std::string extra;

                if (!(data >> address >> value) || data >> extra)
                    throw std::runtime_error("Invalid data");

                checkAddress(address);
                program.initialMemory.write(address, value);
            }
            else if (section == ".code") {
                std::unique_ptr<Instruction> cmd;

                if (word == "ADD" || word == "SUB") {
                    int a = readRegister(stream);
                    readComma(stream);
                    int b = readRegister(stream);
                    readComma(stream);
                    int c = readRegister(stream);

                    Op op = word == "ADD" ? Op::ADD : Op::SUB;

                    cmd = std::make_unique<ArithmeticInstruction>(
                        op, a, b, c);
                }
                else if (word == "LOAD" || word == "STORE") {
                    int reg = readRegister(stream);
                    readComma(stream);

                    int address;

                    if (!(stream >> address))
                        throw std::runtime_error("Expected address");

                    checkAddress(address);

                    Op op = word == "LOAD" ? Op::LOAD : Op::STORE;

                    cmd = std::make_unique<MemoryInstruction>(
                        op, reg, address);
                }
                else if (word == "JUMP") {
                    int target;

                    if (!(stream >> target))
                        throw std::runtime_error("Expected target");

                    cmd = std::make_unique<Instruction>(
                        Op::JUMP, target);
                }
                else if (word == "HALT") {
                    cmd = std::make_unique<Instruction>(Op::HALT);
                }
                else {
                    throw std::runtime_error("Unknown instruction");
                }

                std::string extra;

                if (stream >> extra)
                    throw std::runtime_error("Extra operands");

                cmd->text = line;

                program.instructions.push_back(std::move(cmd));
            }
            else {
                throw std::runtime_error("Expected section");
            }
        }
        catch (const std::exception& e) {
            throw std::runtime_error(
                "Line " + std::to_string(lineNumber) +
                ": " + e.what());
        }
    }

    if (input.bad() || (input.fail() && !input.eof()))
        throw std::runtime_error("File reading error");

    if (program.instructions.empty())
        throw std::runtime_error("Empty program");

    // Проверяем адреса переходов
    for (const auto& cmd : program.instructions) {
        if (cmd->op == Op::JUMP &&
            (cmd->a < 0 ||
             cmd->a >= static_cast<int>(program.instructions.size()))) {

            throw std::runtime_error("Invalid jump target");
        }
    }

    return program;
}
