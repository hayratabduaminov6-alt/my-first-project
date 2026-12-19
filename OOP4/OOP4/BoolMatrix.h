#ifndef BOOL_MATRIX_H
#define BOOL_MATRIX_H

#include <iostream>
#include "Temple_array.h"
#include "BoolVector.h"

// Класс "Булева матрица" — динамический массив строк (булевых векторов)
class BoolMatrix {
private:
    DynamicArray<BoolVector> rows; 
    int colCount;                  

public:
    // Конструкторы и деструктор

    void swapCols(int col1, int col2); // Поменять местами два столбца
    BoolMatrix();                                           
    BoolMatrix(int rowCount, int cols, bool value);          
    BoolMatrix(const char* const* charMatrix, int rowCount); 
    BoolMatrix(const BoolMatrix& other);                     
    ~BoolMatrix();                                           

    // Размеры и обмен
    int getRows() const;            
    int getCols() const;           
    void swap(BoolMatrix& other);   

    // Вес и операции над всеми строками
    int weight() const;                    
    int rowWeight(int row) const;         
    BoolVector conjunctionAllRows() const; 
    BoolVector disjunctionAllRows() const; 

    // Изменение отдельных бит в строке row (row — строка j, col — столбец i)
    void invertBit(int row, int col);                         
    void invertBits(int row, int startCol, int count);       
    void setBit(int row, int col, bool value);                 
    void setBits(int row, int startCol, int count, bool value); 

    // Перегрузки операторов
    BoolMatrix& operator=(const BoolMatrix& other);      
    BoolVector& operator[](int row);                     
    const BoolVector& operator[](int row) const;        

    BoolMatrix operator~() const;                        

    BoolMatrix operator&(const BoolMatrix& other) const;
    BoolMatrix& operator&=(const BoolMatrix& other);   

    BoolMatrix operator|(const BoolMatrix& other) const;
    BoolMatrix& operator|=(const BoolMatrix& other);     

    BoolMatrix operator^(const BoolMatrix& other) const; 
    BoolMatrix& operator^=(const BoolMatrix& other);     

    // Потоковый ввод (cin >> m) и вывод (cout << m)
    friend std::ostream& operator<<(std::ostream& out, const BoolMatrix& m);
    friend std::istream& operator>>(std::istream& in, BoolMatrix& m);
};

#endif