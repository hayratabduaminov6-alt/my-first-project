// ============================================================
// main.cpp — объединённая версия
// ============================================================

#include <iostream>
#include <string>
#include <locale.h>
#include <assert.h>
#include <random>

// ============================================================
// 1. IntDynamicArray — объявление класса
// ============================================================
class IntDynamicArray
{
public:
    class iterator;
    class const_iterator;

    IntDynamicArray();
    IntDynamicArray(const int* const arrayData, const int arrayLength, const int arrayCapacity);
    IntDynamicArray(const IntDynamicArray& other);
    IntDynamicArray(IntDynamicArray&& other);
    ~IntDynamicArray();

    IntDynamicArray& operator=(const IntDynamicArray& other);
    IntDynamicArray& operator=(IntDynamicArray&& other);
    IntDynamicArray& operator+=(const int value);
    IntDynamicArray operator+(const int newarrayData) const;
    IntDynamicArray& operator+=(const IntDynamicArray& other);
    IntDynamicArray operator+(const IntDynamicArray& other) const;

    int getLength() const;
    int getCapacity() const;
    int& operator[](const int index);
    const int& operator[](const int index) const;
    int find(const int value) const;
    int findMax() const;
    int findMin() const;

    void swap(IntDynamicArray& other);
    void sort();

    bool insert(int index, int value);
    bool removeAt(int index);
    bool removeByValue(int value);
    bool removeAll(int value);
    bool operator==(const IntDynamicArray& other) const;
    bool operator!=(const IntDynamicArray& other) const;

    friend std::ostream& operator<<(std::ostream& out, const IntDynamicArray& s);
    friend std::istream& operator>>(std::istream& inp, IntDynamicArray& s);

    iterator begin();
    iterator end();

    const_iterator begin() const;
    const_iterator end() const;
    const_iterator cbegin() const;
    const_iterator cend() const;

    void insert(iterator pos, int value);
    bool erase(iterator pos);

private:
    int* arrayData_ = nullptr;
    int arrayLength_ = 0;
    int arrayCapacity_ = 0;

    void resize(int newCapacity);
};

// ============================================================
// 2. IntDynamicArray::iterator / const_iterator
// ============================================================
class IntDynamicArray::iterator
{
public:
    iterator() = default;
    iterator(int* arrayData, int elementIndex);

    bool operator!=(const iterator& otherIterator) const;
    bool operator==(const iterator& other) const;
    iterator& operator++();
    iterator operator++(int);
    iterator operator-(int n) const;
    int& operator*();
    int getelementIndex() const;

private:
    int* arrayData_ = nullptr;
    int elementIndex_ = 0;
};

class IntDynamicArray::const_iterator {
public:
    const_iterator() = default;
    const_iterator(const int* arrayData, int elementIndex);

    bool operator!=(const const_iterator& otherIterator) const;
    bool operator==(const const_iterator& other) const;
    const_iterator& operator++();
    const_iterator operator++(int);
    const_iterator operator-(int n) const;

    const int& operator*() const;
    int getelementIndex() const;

private:
    const int* arrayData_ = nullptr;
    int elementIndex_ = 0;
};

// ============================================================
// 3. IntDynamicArray — реализация
// ============================================================
IntDynamicArray::IntDynamicArray()
    : arrayData_(nullptr), arrayLength_(0), arrayCapacity_(0)
{
    std::cout << "DynamicArray::DynamicArray()" << std::endl;
}

IntDynamicArray::IntDynamicArray(const int* const arrayData, const int arrayLength, const int arrayCapacity)
    : arrayData_(new int[arrayCapacity]), arrayLength_(arrayLength), arrayCapacity_(arrayCapacity)
{
    std::cout << "DynamicArray::DynamicArray(const int* const, const int)" << std::endl;
    for (int index = 0; index < arrayLength_; index++)
        arrayData_[index] = arrayData[index];
}

IntDynamicArray::IntDynamicArray(const IntDynamicArray& other)
    : arrayData_(new int[other.arrayCapacity_]), arrayLength_(other.arrayLength_), arrayCapacity_(other.arrayCapacity_)
{
    std::cout << "DynamicArray::DynamicArray(const DynamicArray&)" << std::endl;
    for (int index = 0; index < arrayLength_; index++)
        arrayData_[index] = other.arrayData_[index];
}

IntDynamicArray::IntDynamicArray(IntDynamicArray&& other)
    : arrayData_(other.arrayData_), arrayLength_(other.arrayLength_), arrayCapacity_(other.arrayCapacity_)
{
    std::cout << "DynamicArray::DynamicArray(DynamicArray&&)" << std::endl;
    other.arrayLength_ = 0;
    other.arrayCapacity_ = 0;
    other.arrayData_ = nullptr;
}

IntDynamicArray::~IntDynamicArray()
{
    std::cout << "DynamicArray::~DynamicArray()" << std::endl;
    delete[] arrayData_;
}

IntDynamicArray& IntDynamicArray::operator=(const IntDynamicArray& other)
{
    std::cout << "DynamicArray::operator=(const DynamicArray&)" << std::endl;
    if (this != &other)
    {
        delete[] arrayData_;
        arrayLength_ = other.arrayLength_;
        arrayCapacity_ = other.arrayCapacity_;
        arrayData_ = new int[arrayCapacity_];
        for (int index = 0; index < arrayLength_; index++)
            arrayData_[index] = other.arrayData_[index];
    }
    return *this;
}

IntDynamicArray& IntDynamicArray::operator=(IntDynamicArray&& other)
{
    std::cout << "DynamicArray::operator=(DynamicArray&&)" << std::endl;
    if (this != &other)
    {
        delete[] arrayData_;
        arrayLength_ = other.arrayLength_;
        other.arrayLength_ = 0;
        arrayCapacity_ = other.arrayCapacity_;
        other.arrayCapacity_ = 0;
        arrayData_ = other.arrayData_;
        other.arrayData_ = nullptr;
    }
    return *this;
}

int IntDynamicArray::getLength() const { return arrayLength_; }
int IntDynamicArray::getCapacity() const { return arrayCapacity_; }

int& IntDynamicArray::operator[](const int index)
{
    assert((index >= 0 && index < arrayLength_) && "Index is out of range.");
    return arrayData_[index];
}

const int& IntDynamicArray::operator[](const int index) const
{
    assert((index >= 0 && index < arrayLength_) && "Index is out of range.");
    return arrayData_[index];
}

void IntDynamicArray::swap(IntDynamicArray& other)
{
    int length = arrayLength_;
    arrayLength_ = other.arrayLength_;
    other.arrayLength_ = length;

    int capacity = arrayCapacity_;
    arrayCapacity_ = other.arrayCapacity_;
    other.arrayCapacity_ = capacity;

    int* data = arrayData_;
    arrayData_ = other.arrayData_;
    other.arrayData_ = data;
}

void IntDynamicArray::resize(int newCapacity)
{
    int* newData = new int[newCapacity];
    for (int index = 0; index < arrayLength_; index++)
        newData[index] = arrayData_[index];
    delete[] arrayData_;
    arrayData_ = newData;
    arrayCapacity_ = newCapacity;
}

IntDynamicArray& IntDynamicArray::operator+=(const int value) {
    if (arrayLength_ == arrayCapacity_)
    {
        int newCapacity = (arrayCapacity_ == 0) ? 1 : arrayCapacity_ * 2;
        resize(newCapacity);
    }
    arrayData_[arrayLength_] = value;
    arrayLength_++;
    return *this;
}

IntDynamicArray& IntDynamicArray::operator+=(const IntDynamicArray& other) {
    if (arrayCapacity_ < arrayLength_ + other.arrayLength_) {
        resize(arrayLength_ + other.arrayLength_);
    }
    for (int j = 0; j < other.arrayLength_; j++) {
        arrayData_[arrayLength_ + j] = other.arrayData_[j];
    }
    arrayLength_ += other.arrayLength_;
    return *this;
}

bool IntDynamicArray::operator==(const IntDynamicArray& other) const {
    if (arrayLength_ == other.arrayLength_) {
        for (int i = 0; i < arrayLength_; i++) {
            if (arrayData_[i] != other.arrayData_[i]) return false;
        }
        return true;
    }
    return false;
}

bool IntDynamicArray::operator!=(const IntDynamicArray& other) const {
    if (arrayLength_ != other.arrayLength_) return true;
    return !(*this == other);
}

IntDynamicArray IntDynamicArray::operator+(const IntDynamicArray& other) const {
    IntDynamicArray newArray(*this);
    newArray += other;
    return newArray;
}

IntDynamicArray IntDynamicArray::operator+(const int newarrayData) const {
    IntDynamicArray newArray(*this);
    newArray += newarrayData;
    return newArray;
}

int IntDynamicArray::find(const int value) const {
    for (int i = 0; i < arrayLength_; i++) {
        if (arrayData_[i] == value) return i;
    }
    return -1;
}

int IntDynamicArray::findMax() const {
    if (arrayLength_) {
        int max = arrayData_[0];
        for (int i = 1; i < arrayLength_; i++)
            if (arrayData_[i] > max) max = arrayData_[i];
        return max;
    }
    return 0;
}

int IntDynamicArray::findMin() const {
    if (arrayLength_) {
        int min = arrayData_[0];
        for (int i = 1; i < arrayLength_; i++)
            if (arrayData_[i] < min) min = arrayData_[i];
        return min;
    }
    return 0;
}

void IntDynamicArray::sort() {
    if (arrayLength_) {
        int a = 0;
        for (int i = 0; i < arrayLength_ - 1; i++) {
            for (int j = 0; j < arrayLength_ - 1; j++) {
                if (arrayData_[j + 1] < arrayData_[j]) {
                    a = arrayData_[j + 1];
                    arrayData_[j + 1] = arrayData_[j];
                    arrayData_[j] = a;
                }
            }
        }
    }
    else std::cout << "error";
}

bool IntDynamicArray::insert(int index, int value) {
    if (index >= 0 && index <= arrayLength_) {
        if (arrayLength_ == arrayCapacity_) {
            int newCapacity = (arrayCapacity_ == 0) ? 1 : arrayCapacity_ * 2;
            resize(newCapacity);
        }
        for (int i = arrayLength_ - 1; i >= index; i--)
            arrayData_[i + 1] = arrayData_[i];
        arrayData_[index] = value;
        arrayLength_++;
        return true;
    }
    return false;
}

bool IntDynamicArray::removeAt(int index) {
    if (index >= 0 && index < arrayLength_) {
        for (int i = index; i < arrayLength_ - 1; i++)
            arrayData_[i] = arrayData_[i + 1];
        arrayLength_--;
        return true;
    }
    return false;
}

bool IntDynamicArray::removeByValue(int value) {
    if (arrayLength_) {
        for (int i = 0; i < arrayLength_; i++) {
            if (arrayData_[i] == value) {
                removeAt(i);
                return true;
            }
        }
    }
    return false;
}

bool IntDynamicArray::removeAll(int value) {
    if (arrayLength_) {
        bool wasDeleted = false;
        for (int i = 0; i < arrayLength_; i++) {
            if (arrayData_[i] == value) {
                removeAt(i);
                i--;
                wasDeleted = true;
            }
        }
        return wasDeleted;
    }
    return false;
}

std::ostream& operator<<(std::ostream& out, const IntDynamicArray& s) {
    for (int i = 0; i < s.arrayLength_; i++)
        out << s.arrayData_[i] << " ";
    return out;
}

std::istream& operator>>(std::istream& inp, IntDynamicArray& s) {
    delete[] s.arrayData_;
    s.arrayData_ = nullptr;
    s.arrayLength_ = 0;
    s.arrayCapacity_ = 0;

    std::cout << "\nВведите число элементов, затем сами элементы, и нажмите Enter: ";
    int count = 0;
    inp >> count;
    s.arrayLength_ = 0;
    for (int i = 0; i < count; i++) {
        int value = 0;
        inp >> value;
        s += value;
    }
    return inp;
}

// iterator / const_iterator реализации
IntDynamicArray::iterator::iterator(int* arrayData, int elementIn)
    : arrayData_(arrayData), elementIndex_(elementIn) {
}

int& IntDynamicArray::iterator::operator*() { return arrayData_[elementIndex_]; }

IntDynamicArray::iterator& IntDynamicArray::iterator::operator++() {
    elementIndex_++;
    return *this;
}

IntDynamicArray::iterator IntDynamicArray::iterator::operator++(int) {
    iterator old(*this);
    ++(*this);
    return old;
}

IntDynamicArray::iterator IntDynamicArray::iterator::operator-(int n) const {
    return iterator(arrayData_, elementIndex_ - n);
}

bool IntDynamicArray::iterator::operator!=(const iterator& otherIterator) const {
    return !(*this == otherIterator);
}

bool IntDynamicArray::iterator::operator==(const iterator& other) const {
    return (arrayData_ == other.arrayData_ && elementIndex_ == other.elementIndex_);
}

int IntDynamicArray::iterator::getelementIndex() const { return elementIndex_; }

void IntDynamicArray::insert(iterator pos, int value) {
    int index = pos.getelementIndex();
    insert(index, value);
}

bool IntDynamicArray::erase(iterator pos) {
    int index = pos.getelementIndex();
    return removeAt(index);
}

IntDynamicArray::iterator IntDynamicArray::begin() { return iterator(arrayData_, 0); }
IntDynamicArray::iterator IntDynamicArray::end() { return iterator(arrayData_, arrayLength_); }

IntDynamicArray::const_iterator::const_iterator(const int* arrayData, int elementIndex)
    : arrayData_(arrayData), elementIndex_(elementIndex) {
}

const int& IntDynamicArray::const_iterator::operator*() const { return arrayData_[elementIndex_]; }

IntDynamicArray::const_iterator& IntDynamicArray::const_iterator::operator++() {
    elementIndex_++;
    return *this;
}

IntDynamicArray::const_iterator IntDynamicArray::const_iterator::operator++(int) {
    const_iterator temp = *this;
    elementIndex_++;
    return temp;
}

IntDynamicArray::const_iterator IntDynamicArray::const_iterator::operator-(int n) const {
    const_iterator temp = *this;
    temp.elementIndex_ -= n;
    return temp;
}

bool IntDynamicArray::const_iterator::operator==(const const_iterator& other) const {
    return (arrayData_ == other.arrayData_) && (elementIndex_ == other.elementIndex_);
}

bool IntDynamicArray::const_iterator::operator!=(const const_iterator& other) const {
    return !(*this == other);
}

int IntDynamicArray::const_iterator::getelementIndex() const { return elementIndex_; }

IntDynamicArray::const_iterator IntDynamicArray::begin() const { return const_iterator(arrayData_, 0); }
IntDynamicArray::const_iterator IntDynamicArray::end() const { return const_iterator(arrayData_, arrayLength_); }
IntDynamicArray::const_iterator IntDynamicArray::cbegin() const { return const_iterator(arrayData_, 0); }
IntDynamicArray::const_iterator IntDynamicArray::cend() const { return const_iterator(arrayData_, arrayLength_); }

// ============================================================
// 4. DynamicArray<T> — объявление шаблонного класса
// ============================================================
template <class T>
class DynamicArray {
public:
    class iterator;
    class const_iterator;

    DynamicArray();
    DynamicArray(const T* const arrayData, const int arrayLength, const int arrayCapacity);
    DynamicArray(const DynamicArray& other);
    DynamicArray(DynamicArray&& other) noexcept;
    ~DynamicArray();

    DynamicArray& operator=(const DynamicArray& other);
    DynamicArray& operator=(DynamicArray&& other) noexcept;
    DynamicArray& operator+=(const T& value);
    DynamicArray operator+(const T& newarrayData) const;
    DynamicArray& operator+=(const DynamicArray& other);
    DynamicArray operator+(const DynamicArray& other) const;

    int getLength() const;
    int getCapacity() const;
    T& operator[](const int index);
    const T& operator[](const int index) const;
    int find(const T& value) const;
    T findMax() const;
    T findMin() const;

    void swap(DynamicArray& other);
    void sort();

    bool insert(int index, const T& value);
    bool removeAt(int index);
    bool removeByValue(const T& value);
    bool removeAll(const T& value);
    bool operator==(const DynamicArray& other) const;
    bool operator!=(const DynamicArray& other) const;

    template <typename U>
    friend std::ostream& operator<<(std::ostream& out, const DynamicArray<U>& s);
    template <typename U>
    friend std::istream& operator>>(std::istream& inp, DynamicArray<U>& s);

    iterator begin();
    iterator end();

    const_iterator begin() const;
    const_iterator end() const;
    const_iterator cbegin() const;
    const_iterator cend() const;

    void insert(iterator pos, const T& value);
    bool erase(iterator pos);

private:
    T* arrayData_ = nullptr;
    int arrayLength_ = 0;
    int arrayCapacity_ = 0;

    void resize(int newCapacity);
};

// ============================================================
// 5. DynamicArray<T>::iterator / const_iterator
// ============================================================
template <typename T>
class DynamicArray<T>::iterator
{
public:
    iterator() = default;
    iterator(T* arrayData, int elementIndex);

    bool operator!=(const iterator& otherIterator) const;
    bool operator==(const iterator& other) const;
    iterator& operator++();
    iterator operator++(int);
    iterator operator-(int n) const;
    T& operator*();
    int getelementIndex() const;

private:
    T* arrayData_ = nullptr;
    int elementIndex_ = 0;
};

template <typename T>
class DynamicArray<T>::const_iterator {
public:
    const_iterator() = default;
    const_iterator(const T* arrayData, int elementIndex);

    bool operator!=(const const_iterator& otherIterator) const;
    bool operator==(const const_iterator& other) const;
    const_iterator& operator++();
    const_iterator operator++(int);
    const_iterator operator-(int n) const;
    const T& operator*() const;
    int getelementIndex() const;

private:
    const T* arrayData_ = nullptr;
    int elementIndex_ = 0;
};

// ============================================================
// 6. DynamicArray<T> — реализация (в том же файле, т.к. шаблон)
// ============================================================
template <typename T>
DynamicArray<T>::DynamicArray()
    : arrayData_(nullptr), arrayLength_(0), arrayCapacity_(0)
{
    std::cout << "DynamicArray::DynamicArray()" << std::endl;
}

template <typename T>
DynamicArray<T>::DynamicArray(const T* const arrayData, const int arrayLength, const int arrayCapacity)
    : arrayData_(new T[arrayCapacity]), arrayLength_(arrayLength), arrayCapacity_(arrayCapacity)
{
    std::cout << "DynamicArray::DynamicArray(const T* const, const int, const int)" << std::endl;
    for (int index = 0; index < arrayLength_; index++)
        arrayData_[index] = arrayData[index];
}

template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray& other)
    : arrayData_(new T[other.arrayCapacity_]), arrayLength_(other.arrayLength_), arrayCapacity_(other.arrayCapacity_)
{
    std::cout << "DynamicArray::DynamicArray(const DynamicArray&)" << std::endl;
    for (int index = 0; index < arrayLength_; index++)
        arrayData_[index] = other.arrayData_[index];
}

template <typename T>
DynamicArray<T>::DynamicArray(DynamicArray&& other) noexcept
    : arrayData_(other.arrayData_), arrayLength_(other.arrayLength_), arrayCapacity_(other.arrayCapacity_)
{
    std::cout << "DynamicArray::DynamicArray(DynamicArray&&)" << std::endl;
    other.arrayLength_ = 0;
    other.arrayCapacity_ = 0;
    other.arrayData_ = nullptr;
}

template <typename T>
DynamicArray<T>::~DynamicArray()
{
    std::cout << "DynamicArray::~DynamicArray()" << std::endl;
    delete[] arrayData_;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray& other)
{
    std::cout << "DynamicArray::operator=(const DynamicArray&)" << std::endl;
    if (this != &other)
    {
        delete[] arrayData_;
        arrayLength_ = other.arrayLength_;
        arrayCapacity_ = other.arrayCapacity_;
        arrayData_ = new T[arrayCapacity_];
        for (int index = 0; index < arrayLength_; index++)
            arrayData_[index] = other.arrayData_[index];
    }
    return *this;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(DynamicArray&& other) noexcept
{
    std::cout << "DynamicArray::operator=(DynamicArray&&)" << std::endl;
    if (this != &other)
    {
        delete[] arrayData_;
        arrayLength_ = other.arrayLength_;
        other.arrayLength_ = 0;
        arrayCapacity_ = other.arrayCapacity_;
        other.arrayCapacity_ = 0;
        arrayData_ = other.arrayData_;
        other.arrayData_ = nullptr;
    }
    return *this;
}

template <typename T>
int DynamicArray<T>::getLength() const { return arrayLength_; }

template <typename T>
int DynamicArray<T>::getCapacity() const { return arrayCapacity_; }

template <typename T>
T& DynamicArray<T>::operator[](const int index)
{
    assert((index >= 0 && index < arrayLength_) && "Index is out of range.");
    return arrayData_[index];
}

template <typename T>
const T& DynamicArray<T>::operator[](const int index) const
{
    assert((index >= 0 && index < arrayLength_) && "Index is out of range.");
    return arrayData_[index];
}

template <typename T>
void DynamicArray<T>::swap(DynamicArray& other)
{
    int length = arrayLength_;
    arrayLength_ = other.arrayLength_;
    other.arrayLength_ = length;

    int capacity = arrayCapacity_;
    arrayCapacity_ = other.arrayCapacity_;
    other.arrayCapacity_ = capacity;

    T* data = arrayData_;
    arrayData_ = other.arrayData_;
    other.arrayData_ = data;
}

template <typename T>
void DynamicArray<T>::resize(int newCapacity)
{
    T* newData = new T[newCapacity];
    for (int index = 0; index < arrayLength_; index++)
        newData[index] = arrayData_[index];
    delete[] arrayData_;
    arrayData_ = newData;
    arrayCapacity_ = newCapacity;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator+=(const T& value) {
    if (arrayLength_ == arrayCapacity_)
    {
        int newCapacity = (arrayCapacity_ == 0) ? 1 : arrayCapacity_ * 2;
        resize(newCapacity);
    }
    arrayData_[arrayLength_] = value;
    arrayLength_++;
    return *this;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator+=(const DynamicArray& other) {
    if (arrayCapacity_ < arrayLength_ + other.arrayLength_) {
        resize(arrayLength_ + other.arrayLength_);
    }
    for (int j = 0; j < other.arrayLength_; j++)
        arrayData_[arrayLength_ + j] = other.arrayData_[j];
    arrayLength_ += other.arrayLength_;
    return *this;
}

template <typename T>
bool DynamicArray<T>::operator==(const DynamicArray& other) const {
    if (arrayLength_ == other.arrayLength_) {
        for (int i = 0; i < arrayLength_; i++)
            if (arrayData_[i] != other.arrayData_[i]) return false;
        return true;
    }
    return false;
}

template <typename T>
bool DynamicArray<T>::operator!=(const DynamicArray& other) const {
    if (arrayLength_ != other.arrayLength_) return true;
    return !(*this == other);
}

template <typename T>
DynamicArray<T> DynamicArray<T>::operator+(const DynamicArray& other) const {
    DynamicArray newArray(*this);
    newArray += other;
    return newArray;
}

template <typename T>
DynamicArray<T> DynamicArray<T>::operator+(const T& newarrayData) const {
    DynamicArray newArray(*this);
    newArray += newarrayData;
    return newArray;
}

template <typename T>
int DynamicArray<T>::find(const T& value) const {
    for (int i = 0; i < arrayLength_; i++)
        if (arrayData_[i] == value) return i;
    return -1;
}

template<typename T>
T DynamicArray<T>::findMax() const {
    if (arrayLength_) {
        T max = arrayData_[0];
        for (int i = 1; i < arrayLength_; i++)
            if (arrayData_[i] > max) max = arrayData_[i];
        return max;
    }
    return T();
}

template<typename T>
T DynamicArray<T>::findMin() const {
    if (arrayLength_) {
        T min = arrayData_[0];
        for (int i = 1; i < arrayLength_; i++)
            if (arrayData_[i] < min) min = arrayData_[i];
        return min;
    }
    return T();
}

template<typename T>
void DynamicArray<T>::sort() {
    if (arrayLength_) {
        T a = T();
        for (int i = 0; i < arrayLength_ - 1; i++) {
            for (int j = 0; j < arrayLength_ - 1; j++) {
                if (arrayData_[j + 1] < arrayData_[j]) {
                    a = arrayData_[j + 1];
                    arrayData_[j + 1] = arrayData_[j];
                    arrayData_[j] = a;
                }
            }
        }
    }
    else std::cout << "error";
}

template<typename T>
bool DynamicArray<T>::insert(int index, const T& value) {
    if (index >= 0 && index <= arrayLength_) {
        if (arrayLength_ == arrayCapacity_) {
            int newCapacity = (arrayCapacity_ == 0) ? 1 : arrayCapacity_ * 2;
            resize(newCapacity);
        }
        for (int i = arrayLength_ - 1; i >= index; i--)
            arrayData_[i + 1] = arrayData_[i];
        arrayData_[index] = value;
        arrayLength_++;
        return true;
    }
    return false;
}

template<typename T>
bool DynamicArray<T>::removeAt(int index) {
    if (index >= 0 && index < arrayLength_) {
        for (int i = index; i < arrayLength_ - 1; i++)
            arrayData_[i] = arrayData_[i + 1];
        arrayLength_--;
        return true;
    }
    return false;
}

template<typename T>
bool DynamicArray<T>::removeByValue(const T& value) {
    if (arrayLength_) {
        for (int i = 0; i < arrayLength_; i++) {
            if (arrayData_[i] == value) {
                removeAt(i);
                return true;
            }
        }
        return false;
    }
    return false;
}

template<typename T>
bool DynamicArray<T>::removeAll(const T& value) {
    if (arrayLength_) {
        bool wasDeleted = false;
        for (int i = 0; i < arrayLength_; i++) {
            if (arrayData_[i] == value) {
                removeAt(i);
                i--;
                wasDeleted = true;
            }
        }
        return wasDeleted;
    }
    return false;
}

template<typename U>
std::ostream& operator<<(std::ostream& out, const DynamicArray<U>& s) {
    for (int i = 0; i < s.arrayLength_; i++)
        out << s.arrayData_[i] << " ";
    return out;
}

template<typename U>
std::istream& operator>>(std::istream& inp, DynamicArray<U>& s) {
    delete[] s.arrayData_;
    s.arrayData_ = nullptr;
    s.arrayLength_ = 0;
    s.arrayCapacity_ = 0;
    std::cout << "\nВведите число элементов, затем сами элементы, и нажмите Enter: ";
    int count = 0;
    inp >> count;
    s.arrayLength_ = 0;
    for (int i = 0; i < count; i++) {
        U value = U();
        inp >> value;
        s += value;
    }
    return inp;
}

template<typename T>
void DynamicArray<T>::insert(iterator pos, const T& value) {
    int index = pos.getelementIndex();
    insert(index, value);
}

template<typename T>
bool DynamicArray<T>::erase(iterator pos) {
    int index = pos.getelementIndex();
    return removeAt(index);
}

template <typename T>
typename DynamicArray<T>::iterator DynamicArray<T>::begin() {
    return iterator(arrayData_, 0);
}

template <typename T>
typename DynamicArray<T>::iterator DynamicArray<T>::end() {
    return iterator(arrayData_, arrayLength_);
}

template <typename T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::begin() const {
    return const_iterator(arrayData_, 0);
}

template <typename T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::end() const {
    return const_iterator(arrayData_, arrayLength_);
}

template <typename T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::cbegin() const {
    return const_iterator(arrayData_, 0);
}

template <typename T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::cend() const {
    return const_iterator(arrayData_, arrayLength_);
}

template <typename T>
DynamicArray<T>::iterator::iterator(T* arrayData, int elementIn)
    : arrayData_(arrayData), elementIndex_(elementIn) {
}

template <typename T>
T& DynamicArray<T>::iterator::operator*() { return arrayData_[elementIndex_]; }

template <typename T>
typename DynamicArray<T>::iterator& DynamicArray<T>::iterator::operator++() {
    elementIndex_++;
    return *this;
}

template <typename T>
typename DynamicArray<T>::iterator DynamicArray<T>::iterator::operator++(int) {
    iterator old(*this);
    ++(*this);
    return old;
}

template <typename T>
typename DynamicArray<T>::iterator DynamicArray<T>::iterator::operator-(int n) const {
    return iterator(arrayData_, elementIndex_ - n);
}

template <typename T>
bool DynamicArray<T>::iterator::operator!=(const iterator& otherIterator) const {
    return !(*this == otherIterator);
}

template <typename T>
bool DynamicArray<T>::iterator::operator==(const iterator& other) const {
    return (arrayData_ == other.arrayData_ && elementIndex_ == other.elementIndex_);
}

template <typename T>
int DynamicArray<T>::iterator::getelementIndex() const { return elementIndex_; }

template <typename T>
DynamicArray<T>::const_iterator::const_iterator(const T* arrayData, int elementIndex)
    : arrayData_(arrayData), elementIndex_(elementIndex) {
}

template <typename T>
const T& DynamicArray<T>::const_iterator::operator*() const {
    return arrayData_[elementIndex_];
}

template <typename T>
typename DynamicArray<T>::const_iterator& DynamicArray<T>::const_iterator::operator++() {
    elementIndex_++;
    return *this;
}

template <typename T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::const_iterator::operator++(int) {
    const_iterator temp = *this;
    elementIndex_++;
    return temp;
}

template <typename T>
typename DynamicArray<T>::const_iterator DynamicArray<T>::const_iterator::operator-(int n) const {
    const_iterator temp = *this;
    temp.elementIndex_ -= n;
    return temp;
}

template <typename T>
bool DynamicArray<T>::const_iterator::operator==(const const_iterator& other) const {
    return (arrayData_ == other.arrayData_) && (elementIndex_ == other.elementIndex_);
}

template <typename T>
bool DynamicArray<T>::const_iterator::operator!=(const const_iterator& other) const {
    return !(*this == other);
}

template <typename T>
int DynamicArray<T>::const_iterator::getelementIndex() const { return elementIndex_; }

// ============================================================
// 7. main
// ============================================================
int main() {
    
#if 0
    std::cout << "=== Блок 1: проверка обычного массива (IntDynamicArray) ===" << std::endl;
    IntDynamicArray intArr;

    std::cin >> intArr;
    std::cout << "Вот массив: " << intArr << std::endl;
    intArr += 50;
    std::cout << "После += 50: " << intArr << " (длина: " << intArr.getLength() << ")" << std::endl;

    std::cout << "Максимальный элемент: " << intArr.findMax() << std::endl;
    std::cout << "Минимальный элемент: " << intArr.findMin() << std::endl;

    intArr += 5;
    std::cout << "До сортировки: " << intArr << std::endl;
    intArr.sort();
    std::cout << "После сортировки: " << intArr << std::endl;

    int c = intArr.removeAt(3);
    std::cout << "deletaAt 3  : " << c << std::endl;
    std::cout << "Массив после удаления " << intArr << std::endl;
    int a = intArr.removeAll(1);
    std::cout << "deletall 1  : " << a << std::endl;
    std::cout << "Массив после удаления " << intArr << std::endl;
    int v = intArr.removeByValue(5);
    std::cout << "deletatByValue 5 : " << v << std::endl;
    std::cout << "Массив после удаления " << intArr << std::endl;
#endif

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(-50, 50);
    DynamicArray <DynamicArray<int>> matr;
    int n;
    std::cout << "Введите размер матрицы : ";
    std::cin >> n;

    for (int i = 0; i < n; i++) {
        DynamicArray<int> row;
        for (int j = 0; j < n; j++) {
            row += dist(gen);
        }
        matr += row;
    }
    std::cout << "\nСгенерированная матрица:\n";
    for (int i = 0; i < matr.getLength(); i++) {
        for (int j = 0; j < matr[i].getLength(); j++) {
            std::cout << matr[i][j] << "\t";
        }
        std::cout << std::endl;
    }

    std::cout << matr[1][1];

#if 0
    auto it1 = intArr.begin();
    ++it1;
    intArr.insert(it1, 99);
    std::cout << "Массив вставки по итератору (99): " << intArr << std::endl;

    std::cout << "\n=== Блок 2: проверка шаблонного класса (DynamicArray<T>) ===" << std::endl;

    std::cout << "\n--- Массив целых чисел (int) ---" << std::endl;
    DynamicArray<int> templateIntArr;

    std::cin >> templateIntArr;
    std::cout << "Вот шаблонный массив: " << templateIntArr << std::endl;

    templateIntArr.sort();
    std::cout << "После сортировки массива: " << templateIntArr << std::endl;

    auto it2 = templateIntArr.begin();
    ++it2;
    templateIntArr.insert(it2, 777);
    std::cout << "Массив вставки по итератору (777): " << templateIntArr << std::endl;

    std::cout << "\n--- Массив строк (std::string) ---" << std::endl;
    DynamicArray<std::string> strArr;

    strArr += "Привет";
    strArr += "Мир";
    strArr += "Программ";
    strArr += "Код";

    std::cout << "Строковый массив: " << strArr << std::endl;

    int index = strArr.find("Программ");
    std::cout << "Индекс элемента 'Программ': " << index << std::endl;

    strArr.sort();
    std::cout << "Строковый массив отсортирован по алфавиту: " << strArr << std::endl;

    std::cout << "\n--- Обход константным итератором и перемещение массива ---" << std::endl;
    std::cout << "Обход через const_iterator: ";
    for (auto cit = strArr.cbegin(); cit != strArr.cend(); ++cit) {
        std::cout << *cit << " ";
    }
    std::cout << std::endl;

    std::cout << "\nПеремещение шаблонного массива через..." << std::endl;
    DynamicArray<int> movedArr = std::move(templateIntArr);
    std::cout << "После перемещения массива: " << movedArr << std::endl;
    std::cout << "Длина старого массива: " << templateIntArr.getLength() << std::endl;
#endif
    return 0;
}