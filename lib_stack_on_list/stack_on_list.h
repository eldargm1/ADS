#pragma once // Защита от повторного включения заголовочного файла при компиляции

#include <cstddef>    // Для типа size_t (размер и количество элементов)
#include <stdexcept>  // Для стандартных исключений (overflow_error, underflow_error, logic_error)
// Подключаем реализацию односвязного списка, на базе которого построен стек
#include "../lib_singly_linked_list/singly_linked_list.h"

template <typename T> // Шаблон класса: стек работает с любым типом данных T
class TStackOnList {
    SinglyLinkedList<T> _data; // Внутренний односвязный список, хранящий элементы стека
    size_t _size;              // Максимально допустимое количество элементов в стеке (лимит)

public:
    // Конструктор с лимитом элементов (по умолчанию 1); explicit защищает от неявных преобразований
    explicit TStackOnList(size_t size = 50);
    // Конструктор копирования: копирует список _data и лимит _size из other
    TStackOnList(const TStackOnList& other);

    // Деструктор по умолчанию: память узлов освободит сам деструктор _data (SinglyLinkedList)
    ~TStackOnList() = default;

    // Кладёт элемент elem на вершину стека (LIFO)
    void push(const T& elem);
    // Снимает и возвращает верхний элемент со стека
    T pop();

    // Возвращает ссылку на верхний элемент без его удаления
    inline T& top() const;
    // Возвращает заданный лимит вместимости стека (_size)
    inline size_t size() const noexcept;

    // Проверяет, пуст ли стек
    inline bool is_empty() const noexcept;
    // Проверяет, достигнут ли максимальный лимит элементов _size
    inline bool is_full() const noexcept;
};

template <typename T>
// Список инициализации: создаём пустой список _data и сохраняем максимальный размер _size
TStackOnList<T>::TStackOnList(size_t size) : _data(), _size(size) {}

template <typename T>
// Копируем внутренний список и лимит размера из другого объекта TStackOnList
TStackOnList<T>::TStackOnList(const TStackOnList& other)
    : _data(other._data), _size(other._size) {
}

template <typename T>
void TStackOnList<T>::push(const T& elem) {
    // Если элементов уже столько, сколько задано в _size — кидаем исключение переполнения
    if (is_full()) {
        throw std::overflow_error("Stack is full, impossible to push");
    }

    // В односвязном списке добавление в начало (push_front) работает за O(1) — это и есть вершина стека
    _data.push_front(elem);
}

template <typename T>
T TStackOnList<T>::pop() {
    // Если стек пуст — снять элемент нельзя, выбрасываем underflow_error
    if (is_empty()) {
        throw std::underflow_error("Stack is empty, impossible to pop");
    }

    // Удаляем и возвращаем первый элемент списка (pop_front) — строгий порядок LIFO за O(1)
    return _data.pop_front();
}

template <typename T>
inline T& TStackOnList<T>::top() const {
    // Читать вершину пустого стека нельзя
    if (is_empty()) {
        throw std::logic_error("Stack is empty, impossible to get top");
    }

    // Берём верхний элемент (начало списка) через метод top() односвязного списка
    return _data.top();
}

template <typename T>
inline size_t TStackOnList<T>::size() const noexcept {
    // Возвращаем максимальную вместимость (_size), а не текущее число элементов
    return _size;
}

template <typename T>
inline bool TStackOnList<T>::is_empty() const noexcept {
    // Стек пуст тогда, когда пуст внутренний список _data
    return _data.is_empty();
}

template <typename T>
inline bool TStackOnList<T>::is_full() const noexcept {
    // Стек полон, когда текущее количество элементов в _data равно лимиту _size
    return _size == _data.size();
}