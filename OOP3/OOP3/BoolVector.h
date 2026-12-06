#ifndef BOOL_VECTOR_H
#define BOOL_VECTOR_H

#include <iostream>

class BoolVector {
private:
    unsigned char* cells; // Массив байтов (1 байт = 8 бит, без знака)
    int bitCount;         // Количество бит в векторе
    int cellCount;        // Количество выделенных байтов

    void clearUnusedBits();

public:
    BoolVector();
    BoolVector(int length, bool value);
    BoolVector(const char* str);
    BoolVector(const BoolVector& other);
    ~BoolVector();

    int getLength() const;
    void swap(BoolVector& other);
    bool getBit(int index) const;
    void setBit(int index, bool value);
    void setBits(int startIndex, int count, bool value);
    void setAll(bool value);
    void invertBit(int index);
    void invertAll();
    int weight() const;

    friend std::ostream& operator<<(std::ostream& out, const BoolVector& v);
    friend std::istream& operator>>(std::istream& in, BoolVector& v);
};

#endif