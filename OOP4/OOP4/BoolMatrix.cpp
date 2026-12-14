#include "BoolMatrix.h"

using namespace std;

// ================= КОНСТРУКТОРЫ И ДЕСТРУКТОР =================

BoolMatrix::BoolMatrix() {
    colCount = 0;
}

BoolMatrix::BoolMatrix(int rowCount, int cols, bool value) {
    if (rowCount <= 0 || cols <= 0) {
        colCount = 0;
        return;
    }

    colCount = cols;
    for (int i = 0; i < rowCount; i++) {
        BoolVector row(colCount, value);
        rows.add(row);
    }
}

BoolMatrix::BoolMatrix(const char* const* charMatrix, int rowCount) {
    if (charMatrix == nullptr || rowCount <= 0) {
        colCount = 0;
        return;
    }

    for (int i = 0; i < rowCount; i++) {
        BoolVector row(charMatrix[i]);
        rows.add(row);
    }

    colCount = rows[0].getLength();
}

BoolMatrix::BoolMatrix(const BoolMatrix& other) {
    rows = other.rows;
    colCount = other.colCount;
}

BoolMatrix::~BoolMatrix() {
}

// ================= РАЗМЕРЫ, ОБМЕН И ВЕС =================

int BoolMatrix::getRows() const {
    return rows.getSize();
}

int BoolMatrix::getCols() const {
    return colCount;
}

void BoolMatrix::swap(BoolMatrix& other) {
    rows.swap(other.rows);

    int tempCols = colCount;
    colCount = other.colCount;
    other.colCount = tempCols;
}

int BoolMatrix::weight() const {
    int total = 0;
    for (int i = 0; i < getRows(); i++) {
        total += rows[i].weight();
    }
    return total;
}

int BoolMatrix::rowWeight(int row) const {
    if (row < 0 || row >= getRows()) {
        return 0;
    }
    return rows[row].weight();
}

// ================= ИЗМЕНЕНИЕ БИТ В СТРОКЕ =================

void BoolMatrix::invertBit(int row, int col) {
    if (row < 0 || row >= getRows()) {
        return;
    }
    rows[row].invertBit(col);
}

void BoolMatrix::invertBits(int row, int startCol, int count) {
    if (row < 0 || row >= getRows()) {
        return;
    }
    for (int c = 0; c < count; c++) {
        rows[row].invertBit(startCol + c);
    }
}

void BoolMatrix::setBit(int row, int col, bool value) {
    if (row < 0 || row >= getRows()) {
        return;
    }
    rows[row].setBit(col, value);
}

void BoolMatrix::setBits(int row, int startCol, int count, bool value) {
    if (row < 0 || row >= getRows()) {
        return;
    }
    rows[row].setBits(startCol, count, value);
}

// ================= ВВОД И ВЫВОД =================

ostream& operator<<(ostream& out, const BoolMatrix& m) {
    for (int i = 0; i < m.getRows(); i++) {
        out << m.rows[i] << "\n";
    }
    return out;
}

istream& operator>>(istream& in, BoolMatrix& m) {
    int rowCount;
    cout << "Введите количество строк матрицы: ";
    in >> rowCount;

    BoolMatrix temp;
    for (int i = 0; i < rowCount; i++) {
        cout << "Строка " << i << " (из 0 и 1): ";
        BoolVector row;
        in >> row;
        temp.rows.add(row);
    }

    if (temp.getRows() > 0) {
        temp.colCount = temp.rows[0].getLength();
    }

    m.swap(temp);
    return in;
}