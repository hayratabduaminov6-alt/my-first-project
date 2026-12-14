#ifndef BOOL_MATRIX_H
#define BOOL_MATRIX_H

#include <iostream>
#include "Temple_array.h"
#include "BoolVector.h"

// Класс "Булева матрица" — динамический массив строк (булевых векторов)
class BoolMatrix {
private:
    DynamicArray<BoolVector> rows; // Массив строк матрицы (каждая строка — BoolVector)
    int colCount;                  // Количество столбцов (длина каждой строки)

public:
    // Конструкторы и деструктор
    BoolMatrix();                                            // Пустая матрица (0 x 0)
    BoolMatrix(int rowCount, int cols, bool value);          // Матрица заданного размера из 0 или 1
    BoolMatrix(const char* const* charMatrix, int rowCount); // Из матрицы строк ("101", "010", ...)
    BoolMatrix(const BoolMatrix& other);                     // Конструктор копирования
    ~BoolMatrix();                                           // Деструктор

    // Размеры, обмен и вес
    int getRows() const;            // Получить количество строк
    int getCols() const;            // Получить количество столбцов
    void swap(BoolMatrix& other);   // Поменять содержимое с другой матрицей
    int weight() const;             // Вес всей матрицы (общее число единиц)
    int rowWeight(int row) const;   // Вес j-ой строки

    // Изменение отдельных бит в строке row (row — строка j, col — столбец i)
    void invertBit(int row, int col);                           // Инверсия i-го бита j-ой строки
    void invertBits(int row, int startCol, int count);          // Инверсия k бит j-ой строки с i-го
    void setBit(int row, int col, bool value);                  // Установка i-го бита j-ой строки в 0/1
    void setBits(int row, int startCol, int count, bool value); // Установка k бит j-ой строки с i-го в 0/1

    // Потоковый ввод (cin >> m) и вывод (cout << m)
    friend std::ostream& operator<<(std::ostream& out, const BoolMatrix& m);
    friend std::istream& operator>>(std::istream& in, BoolMatrix& m);
};

#endif