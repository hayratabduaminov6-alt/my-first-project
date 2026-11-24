// 1. Конструкторы
IntArray::IntArray()
{
    capacity = 2;
    size = 0;
    data = new int[capacity];
}

IntArray::IntArray(const int* arr, int count)
{
    if (count <= 0)
    {
        capacity = 2;
        size = 0;
        data = new int[capacity];
    }
    else
    {
        capacity = count;
        size = count;
        data = new int[capacity];
        for (int i = 0; i < count; i++)
            data[i] = arr[i];
    }
}

IntArray::IntArray(const IntArray& other)
{
    size = other.size;
    capacity = other.capacity;
    data = new int[capacity];
    for (int i = 0; i < size; i++)
        data[i] = other.data[i];
}

IntArray::IntArray(IntArray&& other) noexcept
{
    data = other.data;
    size = other.size;
    capacity = other.capacity;
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
}

// 2. Деструктор
IntArray::~IntArray()
{
    delete[] data;
}

// 3. Размер и вместимость
int IntArray::getSize() const { return size; }
int IntArray::getCapacity() const { return capacity; }

// 4. Swap
void IntArray::swap(IntArray& other)
{
    int* tempData = data; data = other.data; other.data = tempData;
    int tempSize = size; size = other.size; other.size = tempSize;
    int tempCap = capacity; capacity = other.capacity; other.capacity = tempCap;
}

// 5. Поиск
int IntArray::indexOf(int value) const
{
    for (int i = 0; i < size; i++)
        if (data[i] == value) return i;
    return -1;
}

// 7. Сортировка (Шелл)
void IntArray::sort()
{
    for (int gap = size / 2; gap > 0; gap = gap / 2)
    {
        for (int b = 0; b < gap; b++)
        {
            int j = b + gap;
            while (j < size)
            {
                int x = data[j];
                int k = j - gap;
                while (k >= 0 && data[k] > x)
                {
                    data[k + gap] = data[k];
                    k = k - gap;
                }
                data[k + gap] = x;
                j = j + gap;
            }
        }
    }
}

// 8. Вставка
bool IntArray::insertAt(int index, int value)
{
    if (index < 0 || index > size) return false;
    if (size == capacity)
    {
        int newCapacity = capacity * 2;
        int* newData = new int[newCapacity];
        for (int i = 0; i < size; i++) newData[i] = data[i];
        delete[] data; data = newData; capacity = newCapacity;
    }
    for (int i = size - 1; i >= index; i--) data[i + 1] = data[i];
    data[index] = value;
    size++;
    return true;
}

// 9. Удаление по индексу
bool IntArray::removeAt(int index)
{
    if (index < 0 || index >= size) return false;
    for (int i = index; i < size - 1; i++) data[i] = data[i + 1];
    size--;
    if (capacity > 2 && size < capacity / 2)
    {
        int newCapacity = capacity / 2;
        int* newData = new int[newCapacity];
        for (int i = 0; i < size; i++) newData[i] = data[i];
        delete[] data; data = newData; capacity = newCapacity;
    }
    return true;
}

// 10. Удаление по значению
bool IntArray::removeByValue(int value)
{
    int index = indexOf(value);
    if (index == -1) return false;
    removeAt(index);
    return true;
}

// 11. Удаление всех
bool IntArray::removeAllByValue(int value)
{
    bool removed = false;
    int i = 0;
    while (i < size)
    {
        if (data[i] == value) { removeAt(i); removed = true; }
        else i++;
    }
    return removed;
}

// 12. Мин/Макс
int IntArray::findMin() const
{
    if (size == 0) return 0;
    int minVal = data[0];
    for (int i = 1; i < size; i++) if (data[i] < minVal) minVal = data[i];
    return minVal;
}

int IntArray::findMax() const
{
    if (size == 0) return 0;
    int maxVal = data[0];
    for (int i = 1; i < size; i++) if (data[i] > maxVal) maxVal = data[i];
    return maxVal;
}

void IntArray::add(int value)
{
    if (size == capacity)
    {
        int newCapacity = capacity * 2;
        int* newData = new int[newCapacity];
        for (int i = 0; i < size; i++) newData[i] = data[i];
        delete[] data; data = newData; capacity = newCapacity;
    }
    data[size] = value;
    size++;
}

// 14. Итераторы
IntArray::iterator IntArray::begin() { return data; }
IntArray::iterator IntArray::end() { return data + size; }
IntArray::const_iterator IntArray::begin() const { return data; }
IntArray::const_iterator IntArray::end() const { return data + size; }

// 15. Вставка итератором
IntArray::iterator IntArray::insert(iterator pos, int value)
{
    int index = pos - data;
    if (index < 0 || index > size) return data + size;
    insertAt(index, value);
    return data + index;
}

// 16. Удаление итератором
IntArray::iterator IntArray::erase(iterator pos)
{
    int index = pos - data;
    if (index < 0 || index >= size) return data + size;
    removeAt(index);
    return data + index;
}

// 17. Удаление диапазона
IntArray::iterator IntArray::erase(iterator first, iterator last)
{
    int startIndex = first - data;
    int endIndex = last - data;
    if (startIndex < 0 || startIndex > size || endIndex < startIndex || endIndex > size) return data + size;
    int count = endIndex - startIndex;
    if (count == 0) return data + startIndex;
    for (int i = endIndex; i < size; i++) data[i - count] = data[i];
    size = size - count;
    if (capacity > 2 && size < capacity / 2)
    {
        int newCapacity = capacity / 2;
        int* newData = new int[newCapacity];
        for (int i = 0; i < size; i++) newData[i] = data[i];
        delete[] data; data = newData; capacity = newCapacity;
    }
    return data + startIndex;
}

// 19. Перегрузки
int& IntArray::operator[](int index) { return data[index]; }
const int& IntArray::operator[](int index) const { return data[index]; }

IntArray& IntArray::operator=(const IntArray& other)
{
    if (this == &other) return *this;
    delete[] data;
    size = other.size;
    capacity = other.capacity;
    data = new int[capacity];
    for (int i = 0; i < size; i++) data[i] = other.data[i];
    return *this;
}

IntArray& IntArray::operator+=(int value) { insertAt(size, value); return *this; }
IntArray IntArray::operator+(int value) const { IntArray result(*this); result += value; return result; }
IntArray& IntArray::operator+=(const IntArray& other) { for (int i = 0; i < other.size; i++) insertAt(size, other.data[i]); return *this; }
IntArray IntArray::operator+(const IntArray& other) const { IntArray result(*this); result += other; return result; }

IntArray& IntArray::operator=(IntArray&& other) noexcept
{
    if (this == &other) return *this;
    delete[] data;
    data = other.data;
    size = other.size;
    capacity = other.capacity;
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
    return *this;
}

bool IntArray::operator==(const IntArray& other) const
{
    if (size != other.size) return false;
    for (int i = 0; i < size; i++) if (data[i] != other.data[i]) return false;
    return true;
}

bool IntArray::operator!=(const IntArray& other) const { return !(*this == other); }

// Потоковый вывод и ввод
std::ostream& operator<<(std::ostream& os, const IntArray& arr)
{
    os << "[";
    for (int i = 0; i < arr.size; i++)
    {
        os << arr.data[i];
        if (i < arr.size - 1) os << ", ";
    }
    os << "]";
    return os;
}

std::istream& operator>>(std::istream& is, IntArray& arr)
{
    int n;
    std::cout << "Сколько элементов ввести? ";
    is >> n;
    while (arr.size > 0) arr.removeAt(arr.size - 1);
    for (int i = 0; i < n; i++)
    {
        int value;
        std::cout << "Элемент " << (i + 1) << ": ";
        is >> value;
        arr.insertAt(arr.size, value);
    }
    return is;
}