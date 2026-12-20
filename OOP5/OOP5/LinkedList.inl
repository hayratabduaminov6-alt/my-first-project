// ================= КОНСТРУКТОРЫ И ДЕСТРУКТОР =================

template <typename T>
LinkedList<T>::LinkedList() {
    head = nullptr;
    tail = nullptr;
    size = 0;
}

template <typename T>
LinkedList<T>::LinkedList(const T* arr, int count) {
    head = nullptr;
    tail = nullptr;
    size = 0;

    if (arr != nullptr && count > 0) {
        for (int i = 0; i < count; i++) {
            pushBack(arr[i]);
        }
    }
}

template <typename T>
LinkedList<T>::LinkedList(const LinkedList<T>& other) {
    head = nullptr;
    tail = nullptr;
    size = 0;

    ListNode<T>* cur = other.head;
    while (cur != nullptr) {
        pushBack(cur->data);
        cur = cur->next;
    }
}

template <typename T>
LinkedList<T>::~LinkedList() {
    clear();
}

// ================= БАЗОВЫЕ МЕТОДЫ =================

template <typename T>
int LinkedList<T>::getSize() const {
    return size;
}

template <typename T>
bool LinkedList<T>::isEmpty() const {
    return size == 0;
}

template <typename T>
void LinkedList<T>::clear() {
    while (!isEmpty()) {
        popFront();
    }
}

template <typename T>
void LinkedList<T>::swap(LinkedList<T>& other) {
    ListNode<T>* tempHead = head;
    head = other.head;
    other.head = tempHead;

    ListNode<T>* tempTail = tail;
    tail = other.tail;
    other.tail = tempTail;

    int tempSize = size;
    size = other.size;
    other.size = tempSize;
}

// ================= ИТЕРАТОРЫ =================

template <typename T>
typename LinkedList<T>::Iterator LinkedList<T>::begin() {
    return Iterator(head);
}

template <typename T>
typename LinkedList<T>::Iterator LinkedList<T>::end() {
    return Iterator(nullptr);
}

template <typename T>
typename LinkedList<T>::ConstIterator LinkedList<T>::begin() const {
    return ConstIterator(head);
}

template <typename T>
typename LinkedList<T>::ConstIterator LinkedList<T>::end() const {
    return ConstIterator(nullptr);
}

// ================= ПОИСК ПО КЛЮЧУ =================

template <typename T>
typename LinkedList<T>::Iterator LinkedList<T>::find(const T& key) {
    ListNode<T>* cur = head;
    while (cur != nullptr) {
        if (cur->data == key) {
            return Iterator(cur);
        }
        cur = cur->next;
    }
    return Iterator(nullptr); // Не нашли — возвращаем nullptr (end)
}

template <typename T>
typename LinkedList<T>::ConstIterator LinkedList<T>::find(const T& key) const {
    const ListNode<T>* cur = head;
    while (cur != nullptr) {
        if (cur->data == key) {
            return ConstIterator(cur);
        }
        cur = cur->next;
    }
    return ConstIterator(nullptr);
}

// ================= ДОБАВЛЕНИЕ ЭЛЕМЕНТОВ =================

template <typename T>
void LinkedList<T>::pushFront(const T& value) {
    ListNode<T>* newNode = new ListNode<T>(value);

    if (isEmpty()) {
        head = newNode;
        tail = newNode;
    }
    else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    size++;
}

template <typename T>
void LinkedList<T>::pushBack(const T& value) {
    ListNode<T>* newNode = new ListNode<T>(value);

    if (isEmpty()) {
        head = newNode;
        tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    size++;
}

template <typename T>
bool LinkedList<T>::insertAt(int index, const T& value) {
    if (index < 0 || index > size) {
        return false;
    }
    if (index == 0) {
        pushFront(value);
        return true;
    }
    if (index == size) {
        pushBack(value);
        return true;
    }

    ListNode<T>* cur = head;
    for (int i = 0; i < index; i++) {
        cur = cur->next;
    }

    insert(Iterator(cur), value);
    return true;
}

template <typename T>
bool LinkedList<T>::insertAfter(const T& key, const T& value) {
    Iterator it = find(key);
    if (it == nullptr) {
        return false; // Ключ не найден
    }

    if (it.node == tail) {
        pushBack(value);
    }
    else {
        insert(Iterator(it.node->next), value);
    }
    return true;
}

template <typename T>
typename LinkedList<T>::Iterator LinkedList<T>::insert(Iterator pos, const T& value) {
    if (pos.node == nullptr) {
        pushBack(value);
        return Iterator(tail);
    }
    if (pos.node == head) {
        pushFront(value);
        return Iterator(head);
    }

    ListNode<T>* newNode = new ListNode<T>(value);
    ListNode<T>* cur = pos.node;
    ListNode<T>* before = cur->prev;

    before->next = newNode;
    newNode->prev = before;
    newNode->next = cur;
    cur->prev = newNode;

    size++;
    return Iterator(newNode);
}

// ================= УДАЛЕНИЕ ЭЛЕМЕНТОВ =================

template <typename T>
bool LinkedList<T>::popFront() {
    if (isEmpty()) {
        return false;
    }

    ListNode<T>* oldHead = head;
    head = head->next;

    if (head != nullptr) {
        head->prev = nullptr;
    }
    else {
        tail = nullptr; // Список стал пустым
    }

    delete oldHead;
    size--;
    return true;
}

template <typename T>
bool LinkedList<T>::popBack() {
    if (isEmpty()) {
        return false;
    }

    ListNode<T>* oldTail = tail;
    tail = tail->prev;

    if (tail != nullptr) {
        tail->next = nullptr;
    }
    else {
        head = nullptr; // Список стал пустым
    }

    delete oldTail;
    size--;
    return true;
}

template <typename T>
bool LinkedList<T>::removeAt(int index) {
    if (index < 0 || index >= size) {
        return false;
    }

    ListNode<T>* cur = head;
    for (int i = 0; i < index; i++) {
        cur = cur->next;
    }

    erase(Iterator(cur));
    return true;
}

template <typename T>
bool LinkedList<T>::removeByKey(const T& key) {
    Iterator it = find(key);
    if (it == nullptr) {
        return false;
    }
    erase(it);
    return true;
}

template <typename T>
typename LinkedList<T>::Iterator LinkedList<T>::erase(Iterator pos) {
    if (pos.node == nullptr) {
        return end();
    }

    ListNode<T>* target = pos.node;
    ListNode<T>* nextNode = target->next;

    if (target == head) {
        popFront();
    }
    else if (target == tail) {
        popBack();
    }
    else {
        target->prev->next = target->next;
        target->next->prev = target->prev;
        delete target;
        size--;
    }

    return Iterator(nextNode);
}

template <typename T>
typename LinkedList<T>::Iterator LinkedList<T>::erase(Iterator first, Iterator last) {
    Iterator cur = first;
    while (cur != last && cur != end()) {
        cur = erase(cur);
    }
    return cur;
}

// ================= МИНИМУМ, МАКСИМУМ И СОРТИРОВКА =================

template <typename T>
T LinkedList<T>::findMin() const {
    if (isEmpty()) {
        std::cout << "Список пуст!\n";
        return T();
    }

    T minVal = head->data;
    ListNode<T>* cur = head->next;
    while (cur != nullptr) {
        if (cur->data < minVal) {
            minVal = cur->data;
        }
        cur = cur->next;
    }
    return minVal;
}

template <typename T>
T LinkedList<T>::findMax() const {
    if (isEmpty()) {
        std::cout << "Список пуст!\n";
        return T();
    }

    T maxVal = head->data;
    ListNode<T>* cur = head->next;
    while (cur != nullptr) {
        if (cur->data > maxVal) {
            maxVal = cur->data;
        }
        cur = cur->next;
    }
    return maxVal;
}

// Простая сортировка пузырьком (меняем значения в соседних узлах)
template <typename T>
void LinkedList<T>::sort() {
    if (size < 2) {
        return;
    }

    for (int i = 0; i < size - 1; i++) {
        ListNode<T>* cur = head;
        while (cur->next != nullptr) {
            if (cur->data > cur->next->data) {
                T temp = cur->data;
                cur->data = cur->next->data;
                cur->next->data = temp;
            }
            cur = cur->next;
        }
    }
}

// ================= ПЕРЕГРУЗКИ ОПЕРАТОРОВ =================

template <typename T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList<T>& other) {
    if (this == &other) {
        return *this;
    }
    LinkedList<T> copy(other);
    swap(copy);
    return *this;
}

template <typename T>
T& LinkedList<T>::operator[](int index) {
    ListNode<T>* cur = head;
    for (int i = 0; i < index; i++) {
        cur = cur->next;
    }
    return cur->data;
}

template <typename T>
const T& LinkedList<T>::operator[](int index) const {
    const ListNode<T>* cur = head;
    for (int i = 0; i < index; i++) {
        cur = cur->next;
    }
    return cur->data;
}

template <typename T>
bool LinkedList<T>::operator==(const LinkedList<T>& other) const {
    if (size != other.size) {
        return false;
    }

    const ListNode<T>* a = head;
    const ListNode<T>* b = other.head;
    while (a != nullptr) {
        if (a->data != b->data) {
            return false;
        }
        a = a->next;
        b = b->next;
    }
    return true;
}

template <typename T>
bool LinkedList<T>::operator!=(const LinkedList<T>& other) const {
    return !(*this == other);
}

template <typename T>
LinkedList<T>& LinkedList<T>::operator+=(const LinkedList<T>& other) {
    LinkedList<T> copy(other); // Копия на случай list += list
    ListNode<T>* cur = copy.head;
    while (cur != nullptr) {
        pushBack(cur->data);
        cur = cur->next;
    }
    return *this;
}

template <typename T>
LinkedList<T> LinkedList<T>::operator+(const LinkedList<T>& other) const {
    LinkedList<T> result(*this);
    result += other;
    return result;
}

// ================= ПОТОКОВЫЙ ВВОД И ВЫВОД =================

template <typename T>
std::ostream& operator<<(std::ostream& out, const LinkedList<T>& list) {
    out << "[";
    const ListNode<T>* cur = list.head;
    while (cur != nullptr) {
        out << cur->data;
        if (cur->next != nullptr) {
            out << ", ";
        }
        cur = cur->next;
    }
    out << "]";
    return out;
}

template <typename T>
std::istream& operator>>(std::istream& in, LinkedList<T>& list) {
    int count;
    std::cout << "Сколько элементов ввести? ";
    in >> count;

    list.clear();
    for (int i = 0; i < count; i++) {
        T value;
        std::cout << "Элемент " << i << ": ";
        in >> value;
        list.pushBack(value);
    }
    return in;
}