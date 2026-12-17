
#include <iostream>

#include "IntArray.h"
#include "Temple_array.h"

using namespace std;
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Temple_array.h" // <-- Класс подключен

using namespace std;

#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Temple_array.h" // <-- Класс подключен

using namespace std;

int main()
{
    srand(time(0));

    int n;
    cout << "Введите размер массива: ";
    cin >> n;

    DynamicArray<double> arr;

    // 1. Заполняем случайными числами
    for (int i = 0; i < n; i++) {
        double randomNumber = ((double)rand() / RAND_MAX * 100.0) - 50.0;
        arr.add(randomNumber);
    }

    // 2. Выводим массив
    cout << "\nМассив: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    // 3. Поиск максимума и минимума
    double max_val = -999.0;
    double min_val = 9999.0; 

    for (int i = 0; i < n; i++) {
        if (arr[i] < 0 && arr[i] > max_val) {
            max_val = arr[i];
        }
        if (arr[i] > 0 && arr[i] < min_val) {
            min_val = arr[i];
        }
    }

    // 4. Вывод
    cout << "\nМаксимальное среди отрицательных: " << max_val << endl;
    cout << "Минимальное среди положительных:  " << min_val << endl;

 
















    // Создаем обычный массив из 7 чисел
    int rawIntArray[] = { 15, 8, 42, 8, 63, 21, 5 };

    // Передаем числа в объект класса IntArray
    IntArray intArray1(rawIntArray, 7);

    cout << "\nСоздаем массив из 7 элементов: "
        << intArray1 << endl;

    // Узнаем количество элементов в массиве
    cout << "Количество элементов в массиве: "
        << intArray1.getSize() << endl;

    // Узнаем вместимость выделенной памяти
    cout << "Вместимость массива: "
        << intArray1.getCapacity() << endl;

    // Добавляем число 99 в конец массива
    intArray1 += 99;

    cout << "\nДобавляем число 99 в конец массива: "
        << intArray1 << endl;

    // Вставляем число 777 на позицию с индексом 2
    intArray1.insertAt(2, 777);

    cout << "\nВставляем число 777 на позицию 2: "
        << intArray1 << endl;

    // Удаляем элемент с индексом 0
    intArray1.removeAt(0);

    cout << "\nУдаляем элемент с индексом 0: "
        << intArray1 << endl;

    // Удаляем все элементы со значением 8
    intArray1.removeAllByValue(8);

    cout << "\nУдаляем все элементы со значением 8: "
        << intArray1 << endl;

    // Сортируем элементы по возрастанию
    intArray1.sort();

    cout << "\nСортируем массив по возрастанию: "
        << intArray1 << endl;

    // Находим самое маленькое число
    cout << "\nМинимальное значение массива: "
        << intArray1.findMin() << endl;

    // Находим самое большое число
    cout << "Максимальное значение массива: "
        << intArray1.findMax() << endl;

    // Перебираем каждый элемент массива
    cout << "\nПеребираем все элементы массива: ";

    for (int& value : intArray1)
    {
        cout << value << " ";
    }

    cout << endl;

    // Удаляем элементы с индексами 1 и 2
    intArray1.erase(
        intArray1.begin() + 1,
        intArray1.begin() + 3
    );

    cout << "\nУдаляем элементы с индексами 1 и 2: "
        << intArray1 << endl;

    // Вставляем число 954 на позицию 1
    intArray1.insert(intArray1.begin() + 1, 954);

    cout << "\nВставляем число 954 на позицию 1: "
        << intArray1 << endl;

    // Создаем второй пустой массив
    IntArray intArray2;

    // Добавляем в него два числа
    intArray2 += 100;
    intArray2 += 200;

    cout << "\nСоздаем второй массив: "
        << intArray2 << endl;

    // Объединяем два массива в новый массив
    IntArray intArray3 = intArray1 + intArray2;

    cout << "Объединяем два массива в новый массив: "
        << intArray3 << endl;

    // Создаем массив, который пользователь заполнит сам
    IntArray customIntArray;

    cout << "\nВводим собственный массив с клавиатуры:" << endl;

    // Считываем количество элементов и сами элементы
    cin >> customIntArray;

    // Показываем массив, который ввел пользователь
    cout << "Выводим введенный массив: "
        << customIntArray << endl;


   

    cout << "\n========== DynamicArray<int> ==========" << endl;

    // Создаем массив из 7 чисел
    int rawArray[] = { 91, 14, 67, 32, 85, 19, 43 };

    // Создаем объект шаблонного класса для целых чисел
    DynamicArray<int> array1(rawArray, 7);

    cout << "\nСоздаем шаблонный массив из чисел: "
        << array1 << endl;

    // Узнаем количество элементов в массиве
    cout << "Количество элементов в массиве: "
        << array1.getSize() << endl;

    // Добавляем число 250 в конец массива
    array1 += 250;

    cout << "\nДобавляем число 250 в конец массива: "
        << array1 << endl;

    // Вставляем число 999 на позицию с индексом 3
    array1.insertAt(3, 999);

    cout << "\nВставляем число 999 на позицию 3: "
        << array1 << endl;

    // Удаляем элемент с индексом 1
    array1.removeAt(1);

    cout << "\nУдаляем элемент с индексом 1: "
        << array1 << endl;

    // Удаляем все элементы со значением 85
    array1.removeAllByValue(85);

    cout << "\nУдаляем все числа 85: "
        << array1 << endl;

    // Сортируем массив по возрастанию
    array1.sort();

    cout << "\nСортируем числа по возрастанию: "
        << array1 << endl;

    // Находим минимальное число
    cout << "\nМинимальное число: "
        << array1.findMin() << endl;

    // Находим максимальное число
    cout << "Максимальное число: "
        << array1.findMax() << endl;

    // Перебираем все элементы массива
    cout << "\nПеребираем все элементы массива: ";

    for (int& value : array1)
    {
        cout << value << " ";
    }

    cout << endl;

    // Удаляем элементы с индексами 2 и 3
    array1.erase(
        array1.begin() + 2,
        array1.begin() + 4
    );

    cout << "\nУдаляем элементы с индексами 2 и 3: "
        << array1 << endl;

    // Вставляем число 444 на позицию 2
    array1.insert(array1.begin() + 2, 444);

    cout << "\nВставляем число 444 на позицию 2: "
        << array1 << endl;

    // Создаем второй пустой шаблонный массив
    DynamicArray<int> array2;

    // Добавляем в него три числа
    array2 += 111;
    array2 += 222;
    array2 += 333;

    cout << "\nСоздаем второй массив: "
        << array2 << endl;

    // Объединяем два массива в новый массив
    DynamicArray<int> array3 = array1 + array2;

    cout << "Объединяем два массива в новый массив: "
        << array3 << endl;

    

    // Создаем массив для самостоятельного ввода
    DynamicArray<int> customArray;

    cout << "\nВводим собственный массив с клавиатуры:" << endl;

    // Вводим числа с клавиатуры
    cin >> customArray;

    // Выводим введенные числа
    cout << "Выводим введенный массив: "
        << customArray << endl;


    
    DynamicArray<int> numbers;

    DynamicArray<float> decimals;

    cout << "\nВводим дробные числа:" << endl;
    cin >> decimals;

    cout << "Массив дробных чисел: " << decimals << endl;


    DynamicArray<string> words;

    cout << "\nВводим строки:" << endl;
    cin >> words;

    cout << "Массив строк: " << words << endl;





    return 0;
}





 