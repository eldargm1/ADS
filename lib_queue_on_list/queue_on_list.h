#pragma once // Защита от повторного включения заголовочного файла при сборке

#include <cstddef>    // Для типа size_t (размер и количество элементов)
#include <stdexcept>  // Для стандартных исключений (overflow_error, underflow_error, logic_error)
// Подключаем реализацию односвязного списка, внутри которого хранятся элементы очереди
#include "../lib_singly_linked_list/singly_linked_list.h"

template <typename T> // Шаблон класса: очередь работает с любым типом данных T
class TQueueOnList {
    SinglyLinkedList<T> _data; // Внутренний односвязный список с элементами очереди
    size_t _size;              // Максимальная вместимость очереди (лимит количества элементов)

public:
    // Конструктор с лимитом элементов (по умолчанию 1); explicit защищает от неявных преобразований
    explicit TQueueOnList(size_t size = 50);
    // Конструктор копирования: копирует список _data и лимит _size из other
    TQueueOnList(const TQueueOnList& other);

    // Деструктор по умолчанию: память узлов освободит сам деструктор _data (SinglyLinkedList)
    ~TQueueOnList() = default;

    // Добавляет элемент element в конец очереди (FIFO)
    void push(const T& element);
    // Удаляет и возвращает элемент из начала очереди
    T pop();

    // Возвращает ссылку на первый элемент очереди (начало) без его удаления
    inline T& front();
    // Возвращает заданный лимит вместимости очереди (_size)
    inline size_t size() const noexcept;

    // Проверяет, пуста ли очередь
    inline bool is_empty() const noexcept;
    // Проверяет, достигнут ли лимит элементов _size
    inline bool is_full() const noexcept;
};

template <typename T>
// Инициализируем пустой список _data и задаём максимальный размер _size
TQueueOnList<T>::TQueueOnList(size_t size) : _data(), _size(size) {}

template <typename T>
// Копируем внутренний список и лимит размера из другого объекта TQueueOnList
TQueueOnList<T>::TQueueOnList(const TQueueOnList& other)
    : _data(other._data), _size(other._size) {
}

template <typename T>
void TQueueOnList<T>::push(const T& element) {
    // Если элементов уже столько, сколько задано в _size — кидаем исключение переполнения
    if (is_full()) {
        throw std::overflow_error("Queue is full, impossible to push");
    }

    // В очередь добавляем в конец (push_back), чтобы соблюдался порядок FIFO
    _data.push_back(element);
}

template <typename T>
T TQueueOnList<T>::pop() {
    // Если очередь пуста — забирать элемент некуда, выбрасываем underflow_error
    if (is_empty()) {
        throw std::underflow_error("Queue is empty, impossible to pop");
    }

    // Забираем первый элемент с начала списка (pop_front) — тот, кто пришёл раньше всех
    return _data.pop_front();
}

template <typename T>
inline size_t TQueueOnList<T>::size() const noexcept {
    // Возвращаем лимит вместимости (_size), переданный при создании очереди
    return _size;
}

template <typename T>
inline T& TQueueOnList<T>::front() {
    // Читать начало пустой очереди нельзя
    if (is_empty()) {
        throw std::logic_error("Queue is empty, impossible to get front");
    }

    // В твоём SinglyLinkedList начало списка отдаётся через _data.top() — это и есть первый в очереди
    return _data.top();
}

template <typename T>
inline bool TQueueOnList<T>::is_empty() const noexcept {
    // Очередь пуста, когда пуст внутренний список _data
    return _data.is_empty();
}

template <typename T>
inline bool TQueueOnList<T>::is_full() const noexcept {
    // Очередь полна, когда текущее количество элементов в списке равно лимиту _size
    return _data.size() == _size;
}