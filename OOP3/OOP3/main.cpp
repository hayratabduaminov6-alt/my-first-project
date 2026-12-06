#include <iostream>
#include "BoolVector.h"

using namespace std;

int main() {
    // setlocale(LC_ALL, "Russian");

    BoolVector firstVector("1011001110");
    BoolVector secondVector("1100110011");
    BoolVector allOnes(8, true);
    BoolVector copyVector(firstVector);

    cout << "Первый вектор: " << firstVector << "\n";
    cout << "Длина: " << firstVector.getLength() << ", вес: " << firstVector.weight() << "\n";
    cout << "Второй вектор: " << secondVector << "\n";
    cout << "Вектор из 8 единиц: " << allOnes << "\n";
    cout << "Копия первого вектора: " << copyVector << "\n";

    firstVector.setBits(4, 3, true);
    cout << "Поставили 3 единицы с 4-го бита: " << firstVector << "\n";

    firstVector.invertBit(0);
    cout << "Инвертировали 0-й бит: " << firstVector << "\n";

    firstVector.swap(secondVector);
    cout << "После обмена местами (swap): " << firstVector << " и " << secondVector << "\n";

    return 0;
}