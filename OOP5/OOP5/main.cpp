#include <iostream>
#include <clocale>
#include <string>
#include "LinkedList.h"

using namespace std;

// Проверка итерации по константному списку
void printConstList(const LinkedList<int>& list) {
    cout << "Константный список через ConstIterator: ";
    for (LinkedList<int>::ConstIterator it = list.begin(); it != list.end(); ++it) {
        cout << *it << " ";
    }
    cout << "\n";
}

int main() {
   

    // 1. Создание списка из массива и копирование
    int arr[] = { 5, 2, 8, 1, 9 };
    LinkedList<int> firstList(arr, 5);
    LinkedList<int> secondList(firstList);

    cout << "Первый список: " << firstList << " (размер: " << firstList.getSize() << ")\n";
    cout << "Минимум: " << firstList.findMin() << ", максимум: " << firstList.findMax() << "\n\n";

    // 2. Добавление элементов разными способами
    firstList.pushFront(10);      // В голову
    firstList.pushBack(3);        // В хвост
    firstList.insertAt(2, 77);    // На позицию 2
    firstList.insertAfter(8, 88); // После ключа 8

    auto found = firstList.find(1);
    if (found != nullptr) {
        firstList.insert(found, 55); // Перед найденным итератором
    }
    cout << "После добавлений:  " << firstList << "\n";

    // 3. Изменение через []
    firstList[0] = 100;
    cout << "После [0] = 100:   " << firstList << "\n";

    // 4. Удаление элементов разными способами
    firstList.popFront();         // Из головы
    firstList.popBack();          // Из хвоста
    firstList.removeAt(1);        // По позиции 1
    firstList.removeByKey(88);    // По ключу 88

    auto toDelete = firstList.find(55);
    firstList.erase(toDelete);    // По итератору
    cout << "После удалений:    " << firstList << "\n";

    // 5. Удаление диапазона итераторами
    auto first = firstList.begin();
    ++first;
    auto last = first;
    ++last;
    ++last;
    firstList.erase(first, last);
    cout << "После erase(range):" << firstList << "\n\n";

    // 6. Сортировка и константный итератор
    secondList.sort();
    cout << "Отсортированный второй список: " << secondList << "\n";
    printConstList(secondList);

    // 7. Сравнение, сложение (+, +=) и swap
    cout << "Списки равны? (1 - да, 0 - нет): " << (firstList == secondList) << "\n";
    LinkedList<int> sumList = firstList + secondList;
    cout << "Сложение (+): " << sumList << "\n\n";

    // 8. Проверка работы с другим типом (string)
    LinkedList<string> words;
    words.pushBack("C++");
    words.pushBack("OOP");
    words.pushFront("Lab5");
    cout << "Список строк: " << words << "\n\n";

    // 9. Ввод списка с клавиатуры
    LinkedList<int> userList;
    cin >> userList;
    cout << "Вы ввели: " << userList << "\n";

    return 0;
}