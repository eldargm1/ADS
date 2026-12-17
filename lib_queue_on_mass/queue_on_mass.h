#pragma once // Защита от повторного включения заголовочного файла при сборке

#include <cstddef>    // Для типа size_t (размеры, счётчики и индексы без знака)
#include <stdexcept>  // Для стандартных исключений (invalid_argument, overflow_error и т.д.)

template <typename T> // Шаблон класса: очередь может хранить элементы любого типа T
class TQueueOnMass {
    T* _data;       // Указатель на динамический массив, работающий как кольцевой буфер
    size_t _size;   // Максимальная вместимость очереди (размер выделенного массива)
    size_t _count;  // Текущее количество элементов, реально находящихся в очереди
    size_t _front;  // Индекс первого элемента в очереди (откуда будем забирать по FIFO)
    size_t _back;   // Индекс свободной ячейки, куда встанет следующий элемент при push

public:
    // Конструктор с заданной вместимостью (по умолчанию 1); explicit защищает от неявных приведений
    explicit TQueueOnMass(size_t size = 50);
    // Конструктор копирования: создаёт глубокую копию очереди с сохранением логического порядка FIFO
    TQueueOnMass(const TQueueOnMass& other);

    // Деструктор: освобождает память массива _data
    ~TQueueOnMass();

    // Добавляет элемент element в конец очереди (FIFO)
    void push(const T& element);
    // Удаляет и возвращает первый элемент из начала очереди
    T pop();

    // Возвращает ссылку на первый элемент очереди без его удаления
    inline T& front();
    // Возвращает максимальную вместимость очереди (_size)
    inline size_t size() const noexcept;

    // Проверяет, пуста ли очередь
    inline bool is_empty() const noexcept;
    // Проверяет, заполнена ли очередь полностью
    inline bool is_full() const noexcept;
};

template <typename T>
// Инициализируем поля: задаём вместимость, пустой счётчик и ставим _front и _back на начало (0)
TQueueOnMass<T>::TQueueOnMass(size_t size)
    : _size(size), _count(0), _front(0), _back(0) {
    // Очередь размера 0 создать нельзя — выбрасываем исключение
    if (_size == 0) {
        throw std::invalid_argument("Queue size must be greater than zero");
    }
    _data = new T[_size]; // Выделяем динамический массив нужного размера
}

template <typename T>
// Копируем размеры и индексы из other
TQueueOnMass<T>::TQueueOnMass(const TQueueOnMass& other)
    : _size(other._size),
    _count(other._count),
    _front(other._front),
    _back(other._back) {
    _data = new T[_size]; // Выделяем свой отдельный массив

    size_t this_index = 0;
    size_t other_index = 0;
    // Проходим ровно _count активных элементов: берём по модулю _size (и other._size),
    // потому что элементы в кольцевом массиве могли «завернуться» через конец буфера
    for (size_t i = 0; i < _count; i++) {
        this_index = (_front + i) % _size;
        other_index = (other._front + i) % other._size;
        _data[this_index] = other._data[other_index];
    }
}

template <typename T>
TQueueOnMass<T>::~TQueueOnMass() {
    delete[] _data; // Освобождаем память массива, выделенную через new T[]
}

template <typename T>
void TQueueOnMass<T>::push(const T& element) {
    // Если в очереди уже _count == _size элементов — положить новый нельзя
    if (is_full()) {
        throw std::overflow_error("Queue is full, impossible to push");
    }

    _data[_back] = element;        // Кладем элемент в текущую свободную позицию _back
    _back = (_back + 1) % _size;   // Сдвигаем _back по кругу (если дошли до _size — переходим на 0)
    _count++;                      // Увеличиваем число элементов в очереди
}

template <typename T>
T TQueueOnMass<T>::pop() {
    // Если очередь пуста (_count == 0) — забирать нечего
    if (is_empty()) {
        throw std::underflow_error("Queue is empty, impossible to pop");
    }

    T popped = _data[_front];      // Сохраняем первый элемент, чтобы вернуть его
    _front = (_front + 1) % _size; // Сдвигаем _front по кругу на следующий элемент
    _count--;                      // Уменьшаем число элементов в очереди
    return popped;
}

template <typename T>
inline size_t TQueueOnMass<T>::size() const noexcept {
    return _size; // Возвращаем вместимость очереди
}

template <typename T>
inline T& TQueueOnMass<T>::front() {
    // Смотреть начало пустой очереди нельзя
    if (is_empty()) {
        throw std::logic_error("Queue is empty, impossible to get front");
    }

    return _data[_front]; // Возвращаем ссылку на первый элемент очереди
}

template <typename T>
inline bool TQueueOnMass<T>::is_empty() const noexcept {
    return _count == 0; // Очередь пуста, когда элементов 0
}

template <typename T>
inline bool TQueueOnMass<T>::is_full() const noexcept {
    return _count == _size; // Очередь полна, когда элементов столько же, сколько мест в массиве
}