#include "BoolVector.h"
#include <cstring>
#include <string>

using namespace std;

void BoolVector::clearUnusedBits() {
    int extraBits = cellCount * 8 - bitCount;
    if (cellCount > 0 && extraBits > 0) {
        unsigned char mask = 255 << extraBits;
        cells[cellCount - 1] &= mask;
    }
}

BoolVector::BoolVector() {
    cells = nullptr;
    bitCount = 0;
    cellCount = 0;
}

BoolVector::BoolVector(int length, bool value) {
    if (length <= 0) {
        cells = nullptr;
        bitCount = 0;
        cellCount = 0;
        return;
    }

    bitCount = length;
    cellCount = (bitCount + 7) / 8;
    cells = new unsigned char[cellCount];

    setAll(value);
}

BoolVector::BoolVector(const char* str) {
    if (str == nullptr || str[0] == '\0') {
        cells = nullptr;
        bitCount = 0;
        cellCount = 0;
        return;
    }

    bitCount = (int)strlen(str);
    cellCount = (bitCount + 7) / 8;
    cells = new unsigned char[cellCount];
    setAll(false);

    for (int i = 0; i < bitCount; i++) {
        if (str[i] == '1') {
            setBit(i, true);
        }
    }
}

BoolVector::BoolVector(const BoolVector& other) {
    bitCount = other.bitCount;
    cellCount = other.cellCount;

    if (cellCount > 0) {
        cells = new unsigned char[cellCount];
        for (int i = 0; i < cellCount; i++) {
            cells[i] = other.cells[i];
        }
    }
    else {
        cells = nullptr;
    }
}

BoolVector::~BoolVector() {
    delete[] cells;
}

int BoolVector::getLength() const {
    return bitCount;
}

void BoolVector::swap(BoolVector& other) {
    unsigned char* tempCells = cells;
    cells = other.cells;
    other.cells = tempCells;

    int tempBits = bitCount;
    bitCount = other.bitCount;
    other.bitCount = tempBits;

    int tempCellCount = cellCount;
    cellCount = other.cellCount;
    other.cellCount = tempCellCount;
}

bool BoolVector::getBit(int index) const {
    if (index < 0 || index >= bitCount) {
        return false;
    }
    int cellIndex = index / 8;
    int bitPos = index % 8;
    unsigned char mask = 1 << (7 - bitPos);
    return (cells[cellIndex] & mask) != 0;
}

void BoolVector::setBit(int index, bool value) {
    if (index < 0 || index >= bitCount) {
        return;
    }
    int cellIndex = index / 8;
    int bitPos = index % 8;
    unsigned char mask = 1 << (7 - bitPos);

    if (value) {
        cells[cellIndex] |= mask;
    }
    else {
        cells[cellIndex] &= ~mask;
    }
}

void BoolVector::setBits(int startIndex, int count, bool value) {
    for (int i = 0; i < count; i++) {
        setBit(startIndex + i, value);
    }
}

void BoolVector::setAll(bool value) {
    unsigned char fill = value ? 255 : 0;
    for (int i = 0; i < cellCount; i++) {
        cells[i] = fill;
    }
    clearUnusedBits();
}

void BoolVector::invertBit(int index) {
    if (index < 0 || index >= bitCount) {
        return;
    }
    int cellIndex = index / 8;
    int bitPos = index % 8;
    unsigned char mask = 1 << (7 - bitPos);
    cells[cellIndex] ^= mask;
}

void BoolVector::invertAll() {
    for (int i = 0; i < cellCount; i++) {
        cells[i] = ~cells[i];
    }
    clearUnusedBits();
}

int BoolVector::weight() const {
    int count = 0;
    for (int i = 0; i < bitCount; i++) {
        if (getBit(i)) {
            count++;
        }
    }
    return count;
}

ostream& operator<<(ostream& out, const BoolVector& v) {
    for (int i = 0; i < v.bitCount; i++) {
        out << (v.getBit(i) ? '1' : '0');
    }
    return out;
}

istream& operator>>(istream& in, BoolVector& v) {
    string text;
    in >> text;
    BoolVector temp(text.c_str());
    v.swap(temp);
    return in;
}