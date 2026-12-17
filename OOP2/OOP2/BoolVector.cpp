#include "BoolVector.h"
#include <cstring>
#include <string>

using namespace std;

// ================= МЕТОДЫ КЛАССА BitReference =================

BitReference::BitReference(unsigned char* cellPtr, int bitPos) {
    cell = cellPtr;
    mask = 1 << (7 - bitPos);
}

BitReference::BitReference(const BitReference& other) {
    cell = other.cell;
    mask = other.mask;
}

bool BitReference::getValue() const {
    return (*cell & mask) != 0;
}

void BitReference::setValue(bool value) {
    if (value) {
        *cell |= mask;
    }
    else {
        *cell &= ~mask;
    }
}

BitReference::operator bool() const {
    return getValue();
}

BitReference& BitReference::operator=(bool value) {
    setValue(value);
    return *this;
}

BitReference& BitReference::operator=(const BitReference& other) {
    setValue(other.getValue());
    return *this;
}

bool BitReference::operator~() const {
    return !getValue();
}

bool BitReference::operator&(int value) const {
    return getValue() && (value != 0);
}

bool BitReference::operator&(const BitReference& other) const {
    return getValue() && other.getValue();
}

BitReference& BitReference::operator&=(bool value) {
    setValue(getValue() && value);
    return *this;
}

BitReference& BitReference::operator&=(const BitReference& other) {
    setValue(getValue() && other.getValue());
    return *this;
}

bool BitReference::operator|(int value) const {
    return getValue() || (value != 0);
}

bool BitReference::operator|(const BitReference& other) const {
    return getValue() || other.getValue();
}

BitReference& BitReference::operator|=(bool value) {
    setValue(getValue() || value);
    return *this;
}

BitReference& BitReference::operator|=(const BitReference& other) {
    setValue(getValue() || other.getValue());
    return *this;
}

bool BitReference::operator^(int value) const {
    return getValue() != (value != 0);
}

bool BitReference::operator^(const BitReference& other) const {
    return getValue() != other.getValue();
}

BitReference& BitReference::operator^=(bool value) {
    setValue(getValue() != value);
    return *this;
}

BitReference& BitReference::operator^=(const BitReference& other) {
    setValue(getValue() != other.getValue());
    return *this;
}

bool BitReference::operator==(int value) const {
    return (int)getValue() == value;
}

bool BitReference::operator==(const BitReference& other) const {
    return getValue() == other.getValue();
}

bool BitReference::operator!=(int value) const {
    return (int)getValue() != value;
}

bool BitReference::operator!=(const BitReference& other) const {
    return getValue() != other.getValue();
}

// ================= МЕТОДЫ КЛАССА BoolVector =================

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

// ================= ПЕРЕГРУЗКИ ОПЕРАТОРОВ =================

BoolVector& BoolVector::operator=(const BoolVector& other) {
    if (this == &other) {
        return *this;
    }
    BoolVector copy(other);
    swap(copy);
    return *this;
}

BitReference BoolVector::operator[](int index) {
    int cellIndex = index / 8;
    int bitPos = index % 8;
    return BitReference(&cells[cellIndex], bitPos);
}

bool BoolVector::operator[](int index) const {
    return getBit(index);
}

BoolVector BoolVector::operator~() const {
    BoolVector result(*this);
    result.invertAll();
    return result;
}

BoolVector BoolVector::operator&(const BoolVector& other) const {
    int maxBits = (bitCount > other.bitCount) ? bitCount : other.bitCount;
    BoolVector result(maxBits, false);

    for (int i = 0; i < result.cellCount; i++) {
        unsigned char a = (i < cellCount) ? cells[i] : 0;
        unsigned char b = (i < other.cellCount) ? other.cells[i] : 0;
        result.cells[i] = a & b;
    }
    result.clearUnusedBits();
    return result;
}

BoolVector& BoolVector::operator&=(const BoolVector& other) {
    for (int i = 0; i < cellCount; i++) {
        unsigned char b = (i < other.cellCount) ? other.cells[i] : 0;
        cells[i] &= b;
    }
    clearUnusedBits();
    return *this;
}

BoolVector BoolVector::operator|(const BoolVector& other) const {
    int maxBits = (bitCount > other.bitCount) ? bitCount : other.bitCount;
    BoolVector result(maxBits, false);

    for (int i = 0; i < result.cellCount; i++) {
        unsigned char a = (i < cellCount) ? cells[i] : 0;
        unsigned char b = (i < other.cellCount) ? other.cells[i] : 0;
        result.cells[i] = a | b;
    }
    result.clearUnusedBits();
    return result;
}

BoolVector& BoolVector::operator|=(const BoolVector& other) {
    for (int i = 0; i < cellCount; i++) {
        unsigned char b = (i < other.cellCount) ? other.cells[i] : 0;
        cells[i] |= b;
    }
    clearUnusedBits();
    return *this;
}

BoolVector BoolVector::operator^(const BoolVector& other) const {
    int maxBits = (bitCount > other.bitCount) ? bitCount : other.bitCount;
    BoolVector result(maxBits, false);

    for (int i = 0; i < result.cellCount; i++) {
        unsigned char a = (i < cellCount) ? cells[i] : 0;
        unsigned char b = (i < other.cellCount) ? other.cells[i] : 0;
        result.cells[i] = a ^ b;
    }
    result.clearUnusedBits();
    return result;
}

BoolVector& BoolVector::operator^=(const BoolVector& other) {
    for (int i = 0; i < cellCount; i++) {
        unsigned char b = (i < other.cellCount) ? other.cells[i] : 0;
        cells[i] ^= b;
    }
    clearUnusedBits();
    return *this;
}

BoolVector& BoolVector::operator<<=(int shift) {
    if (shift <= 0 || bitCount == 0) {
        return *this;
    }
    if (shift >= bitCount) {
        setAll(false);
        return *this;
    }

    int byteShift = shift / 8;
    int bitShift = shift % 8;

    if (byteShift > 0) {
        for (int i = 0; i < cellCount; i++) {
            if (i + byteShift < cellCount) {
                cells[i] = cells[i + byteShift];
            }
            else {
                cells[i] = 0;
            }
        }
    }

    if (bitShift > 0) {
        for (int i = 0; i < cellCount; i++) {
            cells[i] = cells[i] << bitShift;
            if (i + 1 < cellCount) {
                cells[i] |= cells[i + 1] >> (8 - bitShift);
            }
        }
    }

    clearUnusedBits();
    return *this;
}

BoolVector BoolVector::operator<<(int shift) const {
    BoolVector result(*this);
    result <<= shift;
    return result;
}

BoolVector& BoolVector::operator>>=(int shift) {
    if (shift <= 0 || bitCount == 0) {
        return *this;
    }
    if (shift >= bitCount) {
        setAll(false);
        return *this;
    }

    int byteShift = shift / 8;
    int bitShift = shift % 8;

    if (byteShift > 0) {
        for (int i = cellCount - 1; i >= 0; i--) {
            if (i - byteShift >= 0) {
                cells[i] = cells[i - byteShift];
            }
            else {
                cells[i] = 0;
            }
        }
    }

    if (bitShift > 0) {
        for (int i = cellCount - 1; i >= 0; i--) {
            cells[i] = cells[i] >> bitShift;
            if (i - 1 >= 0) {
                cells[i] |= cells[i - 1] << (8 - bitShift);
            }
        }
    }

    clearUnusedBits();
    return *this;
}

BoolVector BoolVector::operator>>(int shift) const {
    BoolVector result(*this);
    result >>= shift;
    return result;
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


void BoolVector::last() {
    for (int i = 0;i < bitCount / 2;i++) {
        bool leftbit = getBit(i);
        bool rightBit = getBit(bitCount - 1 - i);

        setBit(i, rightBit);
        setBit(leftbit, bitCount - 1 - i);

    }
}

void BoolVector::revers() {
    for (int i = 0;i < bitCount / 2;i++) {
        if (getBit(i) != getBit(bitCount - 1 - i)) {
            invertBit(i);
            invertBit(bitCount - 1 - i);
        }
    }
}

int  BoolVector::index() {
    for (int i = 0;i < bitCount;i++) {
        if (getBit(i) == 1) {
            return i;
        }
    }
}


void BoolVector::masiv() {
    for (int i = 0;i < bitCount / 2;i++) {
        bool bitleft = getBit(i);
        bool bitright = getBit(bitCount - 1 - i);

        setBit(i, bitright);
        setBit(bitCount - 1 - i, bitleft);
    }
}
void BoolVector::firstone(){
        int one = weight();
    setAll(false);
    setBits(bitCount - one, one, true);

}


void BoolVector::invert() {
    for (int i = 0;i < bitCount /2;i++) {
        if (getBit(i) != getBit(bitCount - 1 - i)) {
            invertBit(i);
            invertBit(bitCount - i - 1);
        }
    }
}

unsigned long long BoolVector::vector() const {
    unsigned long long result = 0;
    for (int i = 0;i < bitCount;i++) {
        result = result * 2;
        if (getBit(i) == 1) {
            result = result + 1;

        }

    }
    return result;
}



