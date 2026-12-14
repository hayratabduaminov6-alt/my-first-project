#include <iostream>
#include <clocale>
#include "BoolMatrix.h"

using namespace std;

int main() {
    

    const char* raw1[] = {
        "10110",
        "11010",
        "10011"
    };
    const char* raw2[] = {
        "11001",
        "01110",
        "10101"
    };

    BoolMatrix firstMatrix(raw1, 3);
    BoolMatrix secondMatrix(raw2, 3);
    BoolMatrix onesMatrix(2, 4, true);

    cout << "Первая матрица (" << firstMatrix.getRows() << "x" << firstMatrix.getCols() << "):\n";
    cout << firstMatrix << "\n";
    cout << "Вес первой матрицы (всего единиц): " << firstMatrix.weight() << "\n";
    cout << "Вес 1-й строки: " << firstMatrix.rowWeight(1) << "\n\n";

    cout << "Матрица 2x4 из единиц:\n" << onesMatrix << "\n";

    firstMatrix.invertBit(0, 1);
    firstMatrix.invertBits(1, 2, 3);
    firstMatrix.setBit(2, 1, true);
    firstMatrix.setBits(2, 2, 2, false);
    cout << "Первая матрица после изменений:\n" << firstMatrix << "\n";

    firstMatrix.swap(secondMatrix);
    cout << "После обмена местами (swap), теперь в первой матрице:\n" << firstMatrix << "\n";

    return 0;
}