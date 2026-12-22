#include <iostream>
#include <clocale>
#include "BoolVector.h"

using namespace std;

int main() {




    BoolVector firstVector("1011001110");
    cout << "первый вектор " << firstVector << endl;


    BoolVector secondVector("1100110011");
    BoolVector allOnes(8, true);
    BoolVector copyVector(firstVector);

    cout << "Длина первого вектора: " << firstVector.getLength() << "\n";
    cout << "Вес первого вектора: " << firstVector.weight() << "\n";
    cout << "Второй вектор: " << secondVector << "\n";
    cout << "Вектор из 8 единиц: " << allOnes << "\n";
    cout << "Копия первого вектора: " << copyVector << "\n\n";

    cout << "Побитовое И:          " << (firstVector & secondVector) << "\n";
    cout << "Побитовое ИЛИ:       " << (firstVector | secondVector) << "\n";
    cout << "Исключающее ИЛИ:           " << (firstVector ^ secondVector) << "\n";
    cout << "Инверсия первого вектора:  " << (~firstVector) << "\n";
    cout << "Сдвиг первого вектора влево на 3 бита:              " << (firstVector << 3) << "\n";
    cout << "Сдвиг первого вектора вправо на 3 бита:             " << (firstVector >> 3) << "\n\n";

    firstVector[1] = 1;
    firstVector[0] = firstVector[4];
    firstVector[2] &= 0;
    cout << "Первый вектор после изменений через []: " << firstVector << "\n";

    if (firstVector[1] == 1) {
        cout << "Проверка прошла: бит с индексом 1 действительно равен 1.\n";
    }

    firstVector.setBits(4, 3, true);
    cout << "Поставил 3 единицы с 4-го бита:        " << firstVector << "\n";

    firstVector.invertBit(0);
    cout << "Инвертировал 0-й бит:                  " << firstVector << "\n";

    firstVector.swap(secondVector);
    cout << "После обмена местами (swap):\n";
    cout << "  Теперь в первом векторе: " << firstVector << "\n";
    cout << "  Теперь во втором векторе: " << secondVector << "\n\n";

    BoolVector userVector;
    cout << "Введите свой вектор: ";
    cin >> userVector;
    cout << "ввели: " << userVector
        << " (длина: " << userVector.getLength()
        << ", вес: " << userVector.weight() << ")\n";

   
    cout << "13. Уравновешен? (если да то 1 а если нет то 0)  " << firstVector.zero() << "\n";




   BoolVector v1 ("(1111011)");
    int arr1[] = { 1,2,3,1,1,2,1 };
    cout << "1 " << v1.masiv(arr1) << endl;



    cout << " масив " << firstVector.Vector() << endl; 
    firstVector.onefirst();
    cout << "Все 1 в начало " << firstVector << endl; 

    cout << "масив " << firstVector.Desyat() << endl;


    cout << "Расстояние Хэмминга: " << firstVector.hammingDistance(secondVector) << "\n";

    

}