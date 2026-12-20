#pragma once
#include <iostream>
#include <cstddef>

template <typename T>
class LinkedList;

// 1. Класс "Узел списка" (один элемент двусвязного списка)
template <typename T>
class ListNode {
public:
    T data;              // Значение (ключ) элемента
    ListNode<T>* prev;   // Указатель на предыдущий узел
    ListNode<T>* next;   // Указатель на следующий узел

    ListNode(const T& value) {
        data = value;
        prev = nullptr;
        next = nullptr;
    }
};

// Предварительное объявление потоковых операторов
template <typename T>
std::ostream& operator<<(std::ostream& out, const LinkedList<T>& list);

template <typename T>
std::istream& operator>>(std::istream& in, LinkedList<T>& list);

// 2. Класс "Двусвязный список"
template <typename T>
class LinkedList {
private:
    ListNode<T>* head; // Указатель на первый элемент (голову)
    ListNode<T>* tail; // Указатель на последний элемент (хвост)
    int size;          // Количество элементов в списке

public:
    // Обычный итератор (можно читать и менять элементы)
    class Iterator {
    private:
        ListNode<T>* node;
        friend class LinkedList<T>;
        friend class ConstIterator;

    public:
        Iterator(ListNode<T>* ptr = nullptr) { node = ptr; }

        T& operator*() const { return node->data; }
        T* operator->() const { return &(node->data); }

        Iterator& operator++() { // ++it
            if (node != nullptr) node = node->next;
            return *this;
        }

        Iterator operator++(int) { // it++
            Iterator copy = *this;
            ++(*this);
            return copy;
        }

        bool operator==(const Iterator& other) const { return node == other.node; }
        bool operator!=(const Iterator& other) const { return node != other.node; }
        bool operator==(std::nullptr_t) const { return node == nullptr; }
        bool operator!=(std::nullptr_t) const { return node != nullptr; }
    };

    // Константный итератор (только чтение, для const LinkedList)
    class ConstIterator {
    private:
        const ListNode<T>* node;
        friend class LinkedList<T>;

    public:
        ConstIterator(const ListNode<T>* ptr = nullptr) { node = ptr; }
        ConstIterator(const Iterator& it) { node = it.node; }

        const T& operator*() const { return node->data; }
        const T* operator->() const { return &(node->data); }

        ConstIterator& operator++() { // ++it
            if (node != nullptr) node = node->next;
            return *this;
        }

        ConstIterator operator++(int) { // it++
            ConstIterator copy = *this;
            ++(*this);
            return copy;
        }

        bool operator==(const ConstIterator& other) const { return node == other.node; }
        bool operator!=(const ConstIterator& other) const { return node != other.node; }
        bool operator==(std::nullptr_t) const { return node == nullptr; }
        bool operator!=(std::nullptr_t) const { return node != nullptr; }
    };

    // Конструкторы и деструктор
    LinkedList();                               // По умолчанию (пустой список)
    LinkedList(const T* arr, int count);        // Из обычного массива
    LinkedList(const LinkedList<T>& other);     // Конструктор копирования
    ~LinkedList();                              // Деструктор

    // Базовые методы
    int getSize() const;                        // Размер списка
    bool isEmpty() const;                       // true, если список пуст
    void clear();                               // Очистка списка
    void swap(LinkedList<T>& other);            // Обмен содержимого с другим списком

    // Итераторы (begin — первый элемент, end — позиция после последнего, т.е. nullptr)
    Iterator begin();
    Iterator end();
    ConstIterator begin() const;
    ConstIterator end() const;

    // Поиск элемента по ключу
    Iterator find(const T& key);
    ConstIterator find(const T& key) const;

    // Добавление элемента
    void pushFront(const T& value);                      // В голову
    void pushBack(const T& value);                       // В хвост
    bool insertAt(int index, const T& value);            // На позицию
    bool insertAfter(const T& key, const T& value);      // После первого вхождения ключа
    Iterator insert(Iterator pos, const T& value);       // Перед итератором pos

    // Удаление элемента
    bool popFront();                                     // Из головы
    bool popBack();                                      // Из хвоста
    bool removeAt(int index);                            // По позиции
    bool removeByKey(const T& key);                      // По ключу (первое вхождение)
    Iterator erase(Iterator pos);                        // По итератору
    Iterator erase(Iterator first, Iterator last);       // Диапазон [first, last)

    // Минимум, максимум и сортировка
    T findMin() const;
    T findMax() const;
    void sort();

    // Перегрузки операторов
    LinkedList<T>& operator=(const LinkedList<T>& other);
    T& operator[](int index);
    const T& operator[](int index) const;
    bool operator==(const LinkedList<T>& other) const;
    bool operator!=(const LinkedList<T>& other) const;
    LinkedList<T>& operator+=(const LinkedList<T>& other);
    LinkedList<T> operator+(const LinkedList<T>& other) const;

    // Потоковый ввод и вывод
    friend std::ostream& operator<< <T>(std::ostream& out, const LinkedList<T>& list);
    friend std::istream& operator>> <T>(std::istream& in, LinkedList<T>& list);
};

#include "LinkedList.inl"