#ifndef BOOL_VECTOR_H
#define BOOL_VECTOR_H

#include <iostream>

class BitReference {
private:
    unsigned char* cell; // Указатель на байт, где хранится бит
    unsigned char mask;  // Маска с единицей на нужной позиции

public:
    BitReference(unsigned char* cellPtr, int bitPos);
    BitReference(const BitReference& other);




    bool getValue() const;
    void setValue(bool value);
   
    operator bool() const;

    BitReference& operator=(bool value);
    BitReference& operator=(const BitReference& other);

    bool operator~() const;

    bool operator&(int value) const;
    bool operator&(const BitReference& other) const;
    BitReference& operator&=(bool value);
    BitReference& operator&=(const BitReference& other);

    bool operator|(int value) const;
    bool operator|(const BitReference& other) const;
    BitReference& operator|=(bool value);
    BitReference& operator|=(const BitReference& other);

    bool operator^(int value) const;
    bool operator^(const BitReference& other) const;
    BitReference& operator^=(bool value);
    BitReference& operator^=(const BitReference& other);

    bool operator==(int value) const;
    bool operator==(const BitReference& other) const;
    bool operator!=(int value) const;
    bool operator!=(const BitReference& other) const;

    unsigned long long toDecimal() const;
};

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
    void revers();
    
    void onefirst();
    void onelast();
    int foundzero() const;
    void pamir();
    BoolVector Vector(const int* index) const;


    BoolVector& operator=(const BoolVector& other);
    BitReference operator[](int index);
    bool operator[](int index) const;

    BoolVector operator~() const;

    BoolVector operator&(const BoolVector& other) const;
    BoolVector& operator&=(const BoolVector& other);

    BoolVector operator|(const BoolVector& other) const;
    BoolVector& operator|=(const BoolVector& other);

    BoolVector operator^(const BoolVector& other) const;
    BoolVector& operator^=(const BoolVector& other);

    BoolVector operator<<(int shift) const;
    BoolVector& operator<<=(int shift);

    BoolVector operator>>(int shift) const;
    BoolVector& operator>>=(int shift);

    friend std::ostream& operator<<(std::ostream& out, const BoolVector& v);
    friend std::istream& operator>>(std::istream& in, BoolVector& v);

    unsigned long long Vector() const;

 
};



#endif