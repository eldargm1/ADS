#pragma once // Защита от повторного включения заголовочного файла при сборке

#include <cstddef>    // Для типа size_t (размеры, индексы и счётчик элементов)
#include <stdexcept>  // Для стандартных исключений (out_of_range, underflow_error)

template <typename T> // Шаблон класса: список может хранить элементы любого типа T
class DLinkedList {
    using List = DLinkedList; // Короткий псевдоним типа списка внутри класса

    // Узел двусвязного списка: хранит значение и ссылки на соседние узлы в обе стороны
    struct Node {
        T _data;     // Данные узла
        Node* _prev; // Указатель на предыдущий узел (или nullptr, если это первый элемент)
        Node* _next; // Указатель на следующий узел (или nullptr, если это последний элемент)

        // Конструктор узла: инициализирует данные и оба указателя (по умолчанию nullptr)
        explicit Node(const T& data, Node* prev = nullptr, Node* next = nullptr)
            : _data(data), _prev(prev), _next(next) {
        }
        Node(const Node&) = default; // Копирование узла по умолчанию
        Node(Node&&) = default;      // Перемещение узла по умолчанию
        ~Node() = default;           // Деструктор узла по умолчанию
    };

    // Двунаправленный итератор: Type может быть Node или const Node (для const_iterator)
    template <typename Type>
    class Iterator {
        Type* _cur;  // Текущий узел (nullptr означает позицию end() — за последним элементом)
        Node* _tail; // Указатель на хвост списка — нужен, чтобы при -- с end() шагнуть на последний элемент

    public:
        // Создаёт итератор на позицию cur с опорой на tail списка
        explicit Iterator(Type* cur = nullptr, Node* tail = nullptr) noexcept
            : _cur(cur), _tail(tail) {
        }
        Iterator(const Iterator&) noexcept = default; // Копирование итератора

        // Разыменование (*it): возвращает ссылку на данные текущего узла
        auto& operator*() const {
            // Если _cur == nullptr (например, end() или пустой список) — элемента там нет
            if (_cur == nullptr) {
                throw std::out_of_range("Null iterator");
            }
            return _cur->_data;
        }

        // Доступ к полям/методам элемента через стрелку (it->поле)
        auto* operator->() const {
            if (_cur == nullptr) {
                throw std::out_of_range("Dereferencing null iterator");
            }
            return &(_cur->_data);
        }

        // Присваивание итераторов с защитой от самоприсваивания
        Iterator& operator=(const Iterator& other) noexcept {
            if (this == &other) {
                return *this;
            }
            _cur = other._cur;
            _tail = other._tail;
            return *this;
        }

        // Префиксный инкремент (++it): сдвигает на следующий узел (доходя до nullptr в конце)
        Iterator& operator++() {
            if (_cur == nullptr) {
                throw std::out_of_range("Iterator out of range");
            }
            _cur = _cur->_next;
            return *this;
        }

        // Постфиксный инкремент (it++): возвращает старое положение итератора, но сдвигает текущий
        Iterator operator++(int) {
            Iterator temp(*this);
            ++(*this);
            return temp;
        }

        // Префиксный декремент (--it): сдвигает на предыдущий узел
        Iterator& operator--() {
            // Особый случай: итератор стоит на end() (_cur == nullptr) — возвращаемся на последний узел _tail
            if (_cur == nullptr) {
                if (_tail == nullptr) {
                    throw std::out_of_range("Iterator out of range");
                }
                _cur = _tail;
                return *this;
            }
            // Если уже стоим на самом первом элементе (_prev == nullptr) — дальше влево идти нельзя
            if (_cur->_prev == nullptr) {
                throw std::out_of_range("Iterator out of range");
            }
            _cur = _cur->_prev;
            return *this;
        }

        // Постфиксный декремент (it--): возвращает старое положение, но сдвигает текущий назад
        Iterator operator--(int) {
            Iterator temp(*this);
            --(*this);
            return temp;
        }

        // Сдвиг на val шагов вперёд (если val < 0 — делегируем в -= с положительным числом)
        Iterator& operator+=(int val) {
            if (val < 0) {
                return *this -= (-val);
            }
            while (val > 0) {
                ++(*this);
                --val;
            }
            return *this;
        }

        // Сдвиг на val шагов назад (если val < 0 — делегируем в += с положительным числом)
        Iterator& operator-=(int val) {
            if (val < 0) {
                return *this += (-val);
            }
            while (val > 0) {
                --(*this);
                --val;
            }
            return *this;
        }

        // Возвращает сдвинутый на val вперёд итератор (it + k), не меняя исходный
        Iterator operator+(int val) const {
            Iterator temp(*this);
            temp += val;
            return temp;
        }

        // Возвращает сдвинутый на val назад итератор (it - k), не меняя исходный
        Iterator operator-(int val) const {
            Iterator temp(*this);
            temp -= val;
            return temp;
        }

        // Сравнение итераторов по текущему узлу
        bool operator==(const Iterator& other) const noexcept {
            return _cur == other._cur;
        }

        // Неравенство — отрицание равенства
        bool operator!=(const Iterator& other) const noexcept {
            return !(*this == other);
        }
    };

    Node* _head;  // Указатель на первый узел списка (или nullptr, если список пуст)
    Node* _tail;  // Указатель на последний узел списка (или nullptr, если список пуст)
    size_t _size; // Текущее количество элементов в списке

public:
    typedef Iterator<Node> iterator;             // Обычный двунаправленный итератор
    typedef Iterator<const Node> const_iterator; // Константный двунаправленный итератор

    // Итератор на первый элемент списка
    iterator begin() noexcept {
        return iterator(_head, _tail);
    }

    // Итератор на позицию "после последнего элемента" (_cur = nullptr, но хранит _tail для --end())
    iterator end() noexcept {
        return iterator(nullptr, _tail);
    }

    // Константные begin() и end() для работы с const DLinkedList
    const_iterator begin() const noexcept {
        return const_iterator(_head, _tail);
    }

    const_iterator end() const noexcept {
        return const_iterator(nullptr, _tail);
    }

    // Конструктор по умолчанию: пустой список
    DLinkedList() noexcept : _head(nullptr), _tail(nullptr), _size(0) {}

    // Конструктор копирования: поэлементно копирует элементы через push_back
    DLinkedList(const DLinkedList& other)
        : _head(nullptr), _tail(nullptr), _size(0) {
        for (Node* cur = other._head; cur != nullptr; cur = cur->_next) {
            push_back(cur->_data);
        }
    }

    // Конструктор перемещения: забирает указатели и размер у other, а сам other обнуляет
    DLinkedList(DLinkedList&& other) noexcept
        : _head(other._head), _tail(other._tail), _size(other._size) {
        other._head = nullptr;
        other._tail = nullptr;
        other._size = 0;
    }

    // Деструктор: освобождает все узлы списка
    ~DLinkedList() {
        clear();
    }

    // Оператор присваивания копированием: очищает текущий список и копирует элементы из other
    List& operator=(const List& other) {
        if (this == &other) {
            return *this;
        }
        clear();
        for (Node* cur = other._head; cur != nullptr; cur = cur->_next) {
            push_back(cur->_data);
        }
        return *this;
    }

    // Оператор присваивания перемещением: очищает текущий список и перехватывает узлы other
    List& operator=(List&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        clear();
        _head = other._head;
        _tail = other._tail;
        _size = other._size;
        other._head = nullptr;
        other._tail = nullptr;
        other._size = 0;
        return *this;
    }

    // Вставка элемента в начало списка за O(1)
    void push_front(const T& element) {
        // Новый узел стоит перед текущей головой: _prev = nullptr, _next = _head
        Node* new_node = new Node(element, nullptr, _head);
        if (_head != nullptr) {
            _head->_prev = new_node; // Старая голова теперь указывает назад на новый узел
        }
        else {
            _tail = new_node; // Если список был пуст, новый узел также становится хвостом
        }
        _head = new_node; // Обновляем голову
        ++_size;          // Увеличиваем размер
    }

    // Вставка элемента в конец списка за O(1)
    void push_back(const T& element) {
        // Новый узел стоит после текущего хвоста: _prev = _tail, _next = nullptr
        Node* new_node = new Node(element, _tail, nullptr);
        if (_tail != nullptr) {
            _tail->_next = new_node; // Старый хвост теперь указывает вперёд на новый узел
        }
        else {
            _head = new_node; // Если список был пуст, новый узел также становится головой
        }
        _tail = new_node; // Обновляем хвост
        ++_size;          // Увеличиваем размер
    }

    // Вставка элемента на позицию по индексу (от 0 до _size)
    Node* insert(const T& element, size_t index) {
        if (index > _size) {
            throw std::out_of_range("Index is out of range");
        }
        if (index == 0) {
            push_front(element);
            return _head;
        }
        if (index == _size) {
            push_back(element);
            return _tail;
        }

        // Доходим до узла cur, который сейчас стоит на позиции index
        Node* cur = _head;
        for (size_t i = 0; i < index; ++i) {
            cur = cur->_next;
        }
        // Вставляем new_node прямо перед cur, связывая все четыре указателя
        Node* new_node = new Node(element, cur->_prev, cur);
        cur->_prev->_next = new_node;
        cur->_prev = new_node;
        ++_size;
        return new_node;
    }

    // Удаление и возврат первого элемента за O(1)
    T pop_front() {
        if (is_empty()) {
            throw std::underflow_error("Can't pop in empty list");
        }
        Node* old_head = _head;
        T popped = old_head->_data;
        _head = _head->_next; // Сдвигаем голову вперёд
        if (_head != nullptr) {
            _head->_prev = nullptr; // У новой головы не должно быть предыдущего узла
        }
        else {
            _tail = nullptr; // Если удалили единственный элемент — список стал пуст, обнуляем _tail
        }
        delete old_head; // Освобождаем старый узел
        --_size;
        return popped;
    }

    // Удаление и возврат последнего элемента за O(1) (благодаря _tail и _prev)
    T pop_back() {
        if (is_empty()) {
            throw std::underflow_error("Can't pop in empty list");
        }
        Node* old_tail = _tail;
        T popped = old_tail->_data;
        _tail = _tail->_prev; // Сдвигаем хвост назад через _prev
        if (_tail != nullptr) {
            _tail->_next = nullptr; // У нового хвоста не должно быть следующего узла
        }
        else {
            _head = nullptr; // Если удалили единственный элемент — список стал пуст, обнуляем _head
        }
        delete old_tail; // Освобождаем старый узел
        --_size;
        return popped;
    }

    // Удаление элемента по индексу (от 0 до _size - 1)
    T erase(size_t index) {
        if (index >= _size) {
            throw std::out_of_range("Index is out of range");
        }
        if (index == 0) {
            return pop_front();
        }
        if (index == _size - 1) {
            return pop_back();
        }

        // Находим узел cur по индексу
        Node* cur = _head;
        for (size_t i = 0; i < index; ++i) {
            cur = cur->_next;
        }
        T popped = cur->_data;
        // Связываем соседние узлы напрямую друг с другом в обход cur
        cur->_prev->_next = cur->_next;
        cur->_next->_prev = cur->_prev;
        delete cur; // Освобождаем удаляемый узел
        --_size;
        return popped;
    }

    // Поиск первого узла с заданным значением (возвращает указатель на узел или nullptr)
    Node* find(const T& element) const noexcept {
        for (Node* cur = _head; cur != nullptr; cur = cur->_next) {
            if (cur->_data == element) {
                return cur;
            }
        }
        return nullptr;
    }

    // Текущее количество элементов
    inline size_t size() const noexcept {
        return _size;
    }

    // Проверка, пуст ли список
    inline bool is_empty() const noexcept {
        return _size == 0;
    }

    // Доступ к первому элементу списка
    inline T& front() const {
        if (is_empty()) {
            throw std::underflow_error("Can't get front in empty list");
        }
        return _head->_data;
    }

    // Доступ к последнему элементу списка
    inline T& back() const {
        if (is_empty()) {
            throw std::underflow_error("Can't get back in empty list");
        }
        return _tail->_data;
    }

private:
    // Удаляет все узлы списка и сбрасывает указатели и размер
    void clear() noexcept {
        Node* cur = _head;
        while (cur != nullptr) {
            Node* next = cur->_next; // Сначала сохраняем _next, чтобы не потерять цепочку после delete
            delete cur;
            cur = next;
        }
        _head = nullptr;
        _tail = nullptr;
        _size = 0;
    }
};