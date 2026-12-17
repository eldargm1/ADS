#pragma once // Защита от повторного включения заголовочного файла при сборке

#include <cstddef>    // Для типа size_t (размеры, счётчики и индексы)
#include <stdexcept>  // Для стандартных исключений (out_of_range, invalid_argument, underflow_error)

template <typename T> // Шаблон класса: список хранит элементы любого типа T
class SinglyLinkedList {
    using List = SinglyLinkedList; // Короткий псевдоним типа списка внутри класса

    // Внутренний узел односвязного списка: хранит значение и указатель только на следующий узел
    struct Node {
        T _data;     // Данные узла
        Node* _next; // Указатель на следующий узел (или nullptr, если узел последний)

        // Конструктор узла: сразу кладёт data и задаёт _next (по умолчанию nullptr)
        explicit Node(const T& data, Node* next = nullptr);
        Node(const Node&) = default; // Копирование узла по умолчанию
        Node(Node&&) = default;      // Перемещение узла по умолчанию

        ~Node() = default; // Деструктор узла по умолчанию (сам узел удаляет внешний код через delete)
    };

    // Однонаправленный итератор по узлам: Type может быть Node или const Node (для const_iterator)
    template <typename Type>
    class Iterator {
        Type* _cur; // Текущий узел, на который указывает итератор (nullptr — конец / за последним элементом)

    public:
        // Создаёт итератор на заданный узел (по умолчанию nullptr)
        explicit Iterator(Type* cur = nullptr) {
            _cur = cur;
        }
        Iterator(const Iterator&) = default; // Копирование итератора

        // Разыменование (*it): возвращает ссылку на данные текущего узла
        auto& operator*() const {
            // Если стоим на nullptr (например, в end() или пустом списке) — брать значение нельзя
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

        // Присваивание одного итератора другому
        Iterator& operator=(const Iterator& other) noexcept {
            if (this == &other) {
                return *this;
            }

            this->_cur = other._cur;

            return *this;
        }

        // Префиксный инкремент (++it): сдвигает на следующий узел и возвращает ссылку на себя
        Iterator& operator++() {
            // Нельзя шагать дальше, если уже дошли до nullptr
            if (_cur == nullptr) {
                throw std::out_of_range("Iterator out of range");
            }

            _cur = _cur->_next;

            return *this;
        }

        // Постфиксный инкремент (it++): сохраняет старое состояние, сдвигает текущий итератор и возвращает старый
        Iterator operator++(int) {
            Iterator temp = *this;

            ++(*this);

            return temp;
        }

        // Сдвиг вперёд на val шагов (it += k)
        Iterator& operator+=(int val) {
            // Шагать назад в односвязном списке через += нельзя — запрещаем отрицательный сдвиг
            if (val < 0) {
                throw std::invalid_argument("+= argument can't be negative");
            }

            // Делаем val шагов по _next, проверяя на каждом шаге, не вышли ли за nullptr
            while (val > 0) {
                if (_cur == nullptr) {
                    throw std::out_of_range("Iterator out of range");
                }

                _cur = _cur->_next;
                --val;
            }

            return *this;
        }

        // Возвращает новый итератор, сдвинутый на val шагов вперёд (it + k), не меняя исходный
        Iterator operator+(int val) const {
            Iterator temp = *this;

            temp += val;

            return temp;
        }

        // Два итератора равны, если указывают на один и тот же узел (или оба на nullptr)
        bool operator==(const Iterator& other) const noexcept {
            return this->_cur == other._cur;
        }

        // Неравенство — просто отрицание равенства
        bool operator!=(const Iterator& other) const noexcept {
            return !(*this == other);
        }
    };

    Node* _head;  // Указатель на первый узел списка (или nullptr, если список пуст)
    Node* _tail;  // Указатель на последний узел списка (или nullptr, если список пуст)
    size_t _size; // Текущее количество узлов в списке

public:
    typedef Iterator<Node> iterator;             // Обычный итератор для изменения элементов
    typedef Iterator<const Node> const_iterator; // Константный итератор для чтения

    // Начало списка — первый узел _head
    iterator begin() noexcept {
        return iterator(_head);
    }

    // Конец списка в односвязном списке — позиция за последним узлом, то есть nullptr
    iterator end() noexcept {
        return iterator(nullptr);
    }

    // Константные версии begin() и end() для const-списков
    const_iterator begin() const noexcept {
        return const_iterator(_head);
    }

    const_iterator end() const noexcept {
        return const_iterator(nullptr);
    }

    SinglyLinkedList();                               // Конструктор пустого списка
    SinglyLinkedList(const SinglyLinkedList& other);  // Конструктор глубокого копирования
    SinglyLinkedList(SinglyLinkedList&& other) noexcept; // Конструктор перемещения (забирает указатели)

    ~SinglyLinkedList(); // Деструктор: очищает все узлы через clear()

    List& operator=(const List& other);     // Копирующее присваивание
    List& operator=(List&& other) noexcept; // Перемещающее присваивание

    void push_front(const T& element);         // Вставка в начало списка за O(1)
    void push_back(const T& element);          // Вставка в конец списка за O(1) (благодаря _tail)
    Node* insert(const T& element, size_t index); // Вставка элемента на позицию по индексу
    Node* insert(const T& element, Node* pos);    // Вставка элемента перед узлом pos

    T pop_front();       // Удаление и возврат первого элемента за O(1)
    T pop_back();        // Удаление и возврат последнего элемента (ищет предпоследний узел)
    T erase(size_t index); // Удаление элемента по индексу
    T erase(Node* pos);    // Удаление конкретного узла pos

    Node* find(const T& element) const noexcept; // Поиск первого узла с заданным значением

    inline size_t size() const noexcept;     // Текущее число элементов (_size)
    inline bool is_empty() const noexcept; // Проверка, пуст ли список (_size == 0)

    inline T& top() const; // Возвращает данные первого элемента (_head->_data)

private:
    void clear() noexcept; // Удаляет все узлы и сбрасывает _head, _tail, _size
};

template <typename T>
// Инициализируем поля узла: данные и указатель на следующий узел
SinglyLinkedList<T>::Node::Node(const T& data, Node* next) {
    _data = data;
    _next = next;
}

template <typename T>
// Пустой список: указателей нет, размер 0
SinglyLinkedList<T>::SinglyLinkedList() {
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
}

template <typename T>
// Конструктор копирования: создаёт независимую копию всех узлов из other
SinglyLinkedList<T>::SinglyLinkedList(const SinglyLinkedList& other) {
    // Если копируем пустой список — просто делаем этот список пустым и выходим
    if (!other._head) {
        _head = nullptr;
        _tail = nullptr;
        _size = 0;
        return;
    }

    // Создаём первый узел с данными головы исходного списка
    _head = new Node(other._head->_data);

    Node* current_this = _head;         // Идём по строящемуся списку
    Node* current_other = other._head->_next; // Идём по оставшимся узлам исходного списка

    // Последовательно создаём копии остальных узлов и связываем их через _next
    while (current_other != nullptr) {
        current_this->_next = new Node(current_other->_data);
        current_this = current_this->_next;
        current_other = current_other->_next;
    }

    _tail = current_this; // Последний созданный узел становится хвостом _tail
    _size = other._size;  // Копируем размер
}

template <typename T>
// Конструктор перемещения: перехватываем готовые узлы other, а сам other обнуляем
SinglyLinkedList<T>::SinglyLinkedList(SinglyLinkedList&& other) noexcept {
    _head = other._head;
    _tail = other._tail;
    _size = other._size;

    // Обнуляем other, чтобы его деструктор не удалил наши узлы
    other._head = nullptr;
    other._tail = nullptr;
    other._size = 0;
}

template <typename T>
// При разрушении списка освобождаем память всех его узлов
SinglyLinkedList<T>::~SinglyLinkedList() {
    clear();
}

template <typename T>
auto SinglyLinkedList<T>::operator=(const List& other) -> List& {
    // Защита от самоприсваивания вида list = list
    if (this == &other) {
        return *this;
    }

    this->clear(); // Удаляем старые узлы текущего списка

    // Если other пуст — оставляем текущий список пустым
    if (!other._head) {
        _head = nullptr;
        _tail = nullptr;
        _size = 0;
        return *this;
    }

    // Копируем первый узел
    _head = new Node(other._head->_data);

    Node* current_this = _head;
    Node* current_other = other._head->_next;

    // Копируем остальные узлы по цепочке
    while (current_other != nullptr) {
        current_this->_next = new Node(current_other->_data);
        current_this = current_this->_next;
        current_other = current_other->_next;
    }

    _tail = current_this;
    _size = other._size;

    return *this;
}

template <typename T>
auto SinglyLinkedList<T>::operator=(List&& other) noexcept -> List& {
    // Защита от самоприсваивания вида list = std::move(list)
    if (this == &other) {
        return *this;
    }

    this->clear(); // Освобождаем свои старые узлы перед перехватом чужих

    // Забираем указатели и размер у other
    _head = other._head;
    _tail = other._tail;
    _size = other._size;

    // Делаем other пустым и безопасным для деструктора
    other._head = nullptr;
    other._tail = nullptr;
    other._size = 0;

    return *this;
}

template <typename T>
void SinglyLinkedList<T>::push_front(const T& element) {
    // Новый узел указывает _next на старую голову _head
    Node* new_node = new Node(element, _head);

    // Если список был пуст, новый узел — одновременно и голова, и хвост
    if (is_empty()) _tail = new_node;

    _head = new_node; // Обновляем голову списка
    _size++;          // Увеличиваем счётчик элементов
}

template <typename T>
void SinglyLinkedList<T>::push_back(const T& element) {
    // Новый узел будет последним, поэтому его _next = nullptr
    Node* new_node = new Node(element);

    // Если список пуст — и _head, и _tail указывают на new_node
    if (is_empty()) {
        _head = new_node;
        _tail = new_node;
        _size++;
        return;
    }

    // Прицепляем новый узел после текущего хвоста и сдвигаем _tail
    _tail->_next = new_node;
    _tail = new_node;

    _size++;
}

template <typename T>
auto SinglyLinkedList<T>::insert(const T& element, size_t index) -> Node* {
    // Вставить можно на любую позицию от 0 до _size включительно (вставка в конец — index == _size)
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

    // Доходим до узла перед нужной позицией (индекс index - 1)
    Node* current_element = _head;
    for (size_t i = 0; i < index - 1; i++) {
        current_element = current_element->_next;
    }

    // Вставляем new_node между current_element и current_element->_next
    Node* new_node = new Node(element, current_element->_next);
    current_element->_next = new_node;

    _size++;
    return new_node;
}

template <typename T>
auto SinglyLinkedList<T>::insert(const T& element, Node* pos) -> Node* {
    // Вставить "перед nullptr" нельзя
    if (pos == nullptr) {
        throw std::invalid_argument("Can't insert before nullptr");
    }
    // Если вставка перед головой — это push_front
    if (pos == _head) {
        push_front(element);
        return _head;
    }

    // Ищем узел current_element, который стоит прямо перед pos
    Node* current_element = _head;
    while (current_element != nullptr && current_element->_next != pos) {
        current_element = current_element->_next;
    }
    // Если дошли до конца и не нашли pos — передан чужой/некорректный указатель
    if (current_element == nullptr) {
        throw std::invalid_argument("Invalid pos to insert");
    }

    // Вклиниваем new_node перед pos
    Node* new_node = new Node(element, pos);
    current_element->_next = new_node;

    _size++;
    return new_node;
}

template <typename T>
T SinglyLinkedList<T>::pop_front() {
    if (is_empty()) {
        throw std::underflow_error("Can't pop in empty list");
    }

    Node* old_head = _head;      // Запоминаем старую голову, чтобы удалить после перепривязки
    T popped = old_head->_data;  // Сохраняем значение удаляемого элемента

    _head = _head->_next; // Сдвигаем голову на следующий элемент (или nullptr, если был 1 элемент)
    delete old_head;      // Освобождаем память удалённого узла

    // Если в списке был ровно 1 элемент, после удаления он стал пуст — обнуляем _tail
    if (_size == 1) _tail = nullptr;

    _size--;
    return popped;
}

template <typename T>
T SinglyLinkedList<T>::pop_back() {
    if (is_empty()) {
        throw std::underflow_error("Can't pop in empty list");
    }

    T popped = _tail->_data; // Сохраняем значение последнего элемента

    // Частный случай: был всего 1 элемент — список становится пустым
    if (_size == 1) {
        delete _head;
        _head = nullptr;
        _tail = nullptr;
        _size--;
        return popped;
    }

    // В односвязном списке нет _prev, поэтому идём с _head до узла прямо перед _tail
    Node* current_element = _head;
    while (current_element->_next != _tail) {
        current_element = current_element->_next;
    }

    _tail = current_element;          // Предпоследний узел становится новым хвостом
    delete current_element->_next;    // Удаляем старый хвост
    current_element->_next = nullptr; // Новый хвост теперь последний, поэтому _next = nullptr

    _size--;
    return popped;
}

template <typename T>
T SinglyLinkedList<T>::erase(size_t index) {
    // Допустимые индексы для удаления: от 0 до _size - 1
    if (index >= _size) {
        throw std::out_of_range("Index is out of range");
    }
    if (index == 0) {
        return pop_front();
    }
    if (index == _size - 1) {
        return pop_back();
    }

    // Находим узел перед удаляемым (индекс index - 1)
    Node* current_element = _head;
    for (size_t i = 0; i < index - 1; i++) {
        current_element = current_element->_next;
    }

    Node* to_pop = current_element->_next; // Узел, который будем удалять
    T popped = to_pop->_data;              // Сохраняем его значение

    current_element->_next = to_pop->_next; // Перекидываем связь в обход to_pop
    delete to_pop;                          // Освобождаем память удаляемого узла

    _size--;
    return popped;
}

template <typename T>
T SinglyLinkedList<T>::erase(Node* pos) {
    if (pos == nullptr) {
        throw std::invalid_argument("Can't erase nullptr");
    }
    if (pos == _head) {
        return pop_front();
    }
    if (pos == _tail) {
        return pop_back();
    }

    // Ищем узел, стоящий перед pos, чтобы перепривязать его _next
    Node* current_element = _head;
    while (current_element != nullptr && current_element->_next != pos) {
        current_element = current_element->_next;
    }
    if (current_element == nullptr) {
        throw std::invalid_argument("Invalid pos to erase");
    }

    T popped = pos->_data;
    current_element->_next = pos->_next; // Вырезаем pos из цепочки

    delete pos; // Освобождаем память узла

    _size--;
    return popped;
}

template <typename T>
auto SinglyLinkedList<T>::find(const T& element) const noexcept -> Node* {
    Node* currentElement = _head;

    // Линейный поиск от начала до конца списка
    while (currentElement != nullptr) {
        if (currentElement->_data == element) {
            return currentElement; // Нашли — возвращаем указатель на узел
        }

        currentElement = currentElement->_next;
    }

    return nullptr; // Не нашли
}

template <typename T>
inline size_t SinglyLinkedList<T>::size() const noexcept {
    return _size; // Возвращаем количество элементов
}

template <typename T>
inline bool SinglyLinkedList<T>::is_empty() const noexcept {
    return _size == 0; // Список пуст, когда элементов 0
}

template <typename T>
inline T& SinglyLinkedList<T>::top() const {
    if (is_empty()) {
        throw std::underflow_error("Can't get top in empty list");
    }

    return this->_head->_data; // Возвращаем элемент из головы списка
}

template <typename T>
void SinglyLinkedList<T>::clear() noexcept {
    Node* currentElement = _head;
    Node* elementToDelete;

    // Проходим по всем узлам и удаляем каждый через delete
    while (currentElement != nullptr) {
        elementToDelete = currentElement;
        currentElement = currentElement->_next;
        delete elementToDelete;
    }

    // Сбрасываем состояние списка в пустое
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
}