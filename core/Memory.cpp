#include "Memory.h"

int Memory::read(int address) const {
    return cells_.at(address);
}

void Memory::write(int address, int value) {
    cells_.at(address) = value;
}

void Memory::reset() {
    cells_.fill(0);
}