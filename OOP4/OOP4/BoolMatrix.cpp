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

// ================= РАЗМЕРЫ И ОБМЕН =================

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

// ================= ВЕС И ОПЕРАЦИИ НАД ВСЕМИ СТРОКАМИ =================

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

BoolVector BoolMatrix::conjunctionAllRows() const {
    if (getRows() == 0) {
        return BoolVector();
    }

    BoolVector result = rows[0];
    for (int i = 1; i < getRows(); i++) {
        result &= rows[i];
    }
    return result;
}

BoolVector BoolMatrix::disjunctionAllRows() const {
    if (getRows() == 0) {
        return BoolVector();
    }

    BoolVector result = rows[0];
    for (int i = 1; i < getRows(); i++) {
        result |= rows[i];
    }
    return result;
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

// ================= ПЕРЕГРУЗКИ ОПЕРАТОРОВ =================

BoolMatrix& BoolMatrix::operator=(const BoolMatrix& other) {
    if (this == &other) {
        return *this;
    }
    rows = other.rows;
    colCount = other.colCount;
    return *this;
}

BoolVector& BoolMatrix::operator[](int row) {
    return rows[row];
}

const BoolVector& BoolMatrix::operator[](int row) const {
    return rows[row];
}

BoolMatrix BoolMatrix::operator~() const {
    BoolMatrix result(*this);
    for (int i = 0; i < result.getRows(); i++) {
        result.rows[i].invertAll();
    }
    return result;
}

BoolMatrix BoolMatrix::operator&(const BoolMatrix& other) const {
    int minRows = (getRows() < other.getRows()) ? getRows() : other.getRows();
    BoolMatrix result;

    for (int i = 0; i < minRows; i++) {
        result.rows.add(rows[i] & other.rows[i]);
    }
    result.colCount = (minRows > 0) ? result.rows[0].getLength() : 0;
    return result;
}

BoolMatrix& BoolMatrix::operator&=(const BoolMatrix& other) {
    int minRows = (getRows() < other.getRows()) ? getRows() : other.getRows();
    for (int i = 0; i < minRows; i++) {
        rows[i] &= other.rows[i];
    }
    return *this;
}

BoolMatrix BoolMatrix::operator|(const BoolMatrix& other) const {
    int minRows = (getRows() < other.getRows()) ? getRows() : other.getRows();
    BoolMatrix result;

    for (int i = 0; i < minRows; i++) {
        result.rows.add(rows[i] | other.rows[i]);
    }
    result.colCount = (minRows > 0) ? result.rows[0].getLength() : 0;
    return result;
}

BoolMatrix& BoolMatrix::operator|=(const BoolMatrix& other) {
    int minRows = (getRows() < other.getRows()) ? getRows() : other.getRows();
    for (int i = 0; i < minRows; i++) {
        rows[i] |= other.rows[i];
    }
    return *this;
}

BoolMatrix BoolMatrix::operator^(const BoolMatrix& other) const {
    int minRows = (getRows() < other.getRows()) ? getRows() : other.getRows();
    BoolMatrix result;

    for (int i = 0; i < minRows; i++) {
        result.rows.add(rows[i] ^ other.rows[i]);
    }
    result.colCount = (minRows > 0) ? result.rows[0].getLength() : 0;
    return result;
}

BoolMatrix& BoolMatrix::operator^=(const BoolMatrix& other) {
    int minRows = (getRows() < other.getRows()) ? getRows() : other.getRows();
    for (int i = 0; i < minRows; i++) {
        rows[i] ^= other.rows[i];
    }
    return *this;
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




void BoolMatrix::shiftUp(int k) {
    for (int i = 0;i < getRows() - 1;i++) {
        rows[i].swap(rows[i + 1]);
    }
}
void BoolMatrix::shiftDown(int k) {
   for(int i = getRows()- 1;i>0;i--){
        rows[i].swap(rows[i-1]);
    }
}





void BoolMatrix::swap(int col1, int col2) {
    for (int i = 0;i < getRows();i++) {
        bool temp = rows[i][col1];
        rows[i][col1] = rows[i][col2];
        rows[i][col2] = temp;

    }
}