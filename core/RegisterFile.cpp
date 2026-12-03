#include "RegisterFile.h"

int RegisterFile::read(int index) const {
    return registers_.at(index);
}

void RegisterFile::write(int index, int value) {
    registers_.at(index) = value;
}

void RegisterFile::reset() {
    registers_.fill(0);
}