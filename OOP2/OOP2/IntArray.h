#pragma once
#include <iostream>

class IntArray
{
private:
    int* data;
    int size;
    int capacity;

public:
    // 1. Конструкторы и деструктор
    IntArray();
    IntArray(const int* arr, int count);
    IntArray(const IntArray& other);
    IntArray(IntArray&& other) noexcept;
    ~IntArray();

    // 3. Получение размера и вместимости
    int getSize() const;
    int getCapacity() const; // <--- Добавили для вывода

    // 4. Обмен
    void swap(IntArray& other);

    // 5. Поиск
    int indexOf(int value) const;

    // 7. Сортировка
    void sort();

    // 8-11. Вставка и удаление
    bool insertAt(int index, int value);
    bool removeAt(int index);
    bool removeByValue(int value);
    bool removeAllByValue(int value);

    // 12. Мин/Макс
    int findMin() const;
    int findMax() const;
    void add(int value);

    // 14. Итераторы (нужны для range-for)
    typedef int* iterator;
    typedef const int* const_iterator;
    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;

    // 15-17. Вставка/удаление по итераторам
    iterator insert(iterator pos, int value);
    iterator erase(iterator pos);
    iterator erase(iterator first, iterator last);

    // 19. Перегрузки операторов
    int& operator[](int index);
    const int& operator[](int index) const;
    IntArray& operator=(const IntArray& other);
    IntArray& operator+=(int value);
    IntArray operator+(int value) const;
    IntArray& operator+=(const IntArray& other);
    IntArray operator+(const IntArray& other) const;
    IntArray& operator=(IntArray&& other) noexcept;
    bool operator==(const IntArray& other) const;
    bool operator!=(const IntArray& other) const;

    // Дружественные операторы
    friend std::ostream& operator<<(std::ostream& os, const IntArray& arr);
    friend std::istream& operator>>(std::istream& is, IntArray& arr);
};

#include "IntArray.inl"