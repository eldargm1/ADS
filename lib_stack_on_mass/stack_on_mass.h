#pragma once 

#include <cstddef>    // Для типа size_t (размеры и индексы без знака)
#include <stdexcept>  // Для стандартных исключений (invalid_argument, overflow_error и т.д.)
#include <utility>    // Для std::move (чтобы при pop не делать лишнюю копию объекта)

template <typename T> // Шаблон класса: стек может хранить любой тип T (int, string, свой класс и т.д.)
class TStackOnMass {
    // Специальное значение "пустого верха": поскольку size_t беззнаковый, (-1) превращается
    // в максимальное число size_t — его удобно использовать как маркер "стек пуст", чтобы не путать с индексом 0
    static constexpr size_t kEmptyTop = static_cast<size_t>(-1);

    T* _data;     // Указатель на динамический массив элементов стека
    size_t _size; // Вместимость стека (максимальное число элементов, которое влезет)
    size_t _top;  // Индекс текущего верхнего элемента (или kEmptyTop, если стек пуст)

public:
    // Конструктор: создаёт стек заданной вместимости (по умолчанию 1). explicit запрещает случайные неявные преобразования
    explicit TStackOnMass(size_t size = 50);
    // Конструктор копирования: создаёт новый стек как глубокую копию другого стека
    TStackOnMass(const TStackOnMass& other);

    // Деструктор: освобождает память массива _data при уничтожении объекта
    ~TStackOnMass();

    // Оператор присваивания копированием: заменяет содержимое текущего стека на копию other
    TStackOnMass& operator=(const TStackOnMass& other);

    // Кладёт элемент elem на вершину стека (LIFO)
    void push(const T& elem);
    // Снимает и возвращает верхний элемент со стека
    T pop();

    // Возвращает ссылку на верхний элемент без его удаления (const — не меняет состояние стека)
    inline T& top() const;
    // Возвращает максимальную вместимость стека (_size); noexcept — гарантирует, что исключений не будет
    inline size_t size() const noexcept;

    // Проверяет, пуст ли стек
    inline bool is_empty() const noexcept;
    // Проверяет, заполнен ли стек полностью
    inline bool is_full() const noexcept;
};

template <typename T>
TStackOnMass<T>::TStackOnMass(size_t size) {
    // Стек нулевого размера бессмысленен — сразу кидаем ошибку аргумента
    if (size == 0) {
        throw std::invalid_argument("Stack size must be greater than zero");
    }
    _data = new T[size]; // Выделяем память под массив из size элементов
    _size = size;        // Запоминаем вместимость
    _top = kEmptyTop;    // Сразу после создания стек пуст, поэтому _top = kEmptyTop
}

template <typename T>
TStackOnMass<T>::TStackOnMass(const TStackOnMass& other) {
    _size = other._size; // Копируем вместимость
    _top = other._top;   // Копируем позицию вершины
    _data = new T[_size]; // Выделяем свой отдельный массив, чтобы не делить память с other

    // Копируем элементы только если стек other не пуст (иначе _top == kEmptyTop и идти по нему нельзя)
    if (_top != kEmptyTop) {
        for (size_t i = 0; i <= _top; i++) {
            _data[i] = other._data[i];
        }
    }
}

template <typename T>
TStackOnMass<T>::~TStackOnMass() {
    delete[] _data; // Освобождаем массив, выделенный через new T[...]
}

template <typename T>
TStackOnMass<T>& TStackOnMass<T>::operator=(const TStackOnMass& other) {
    // Защита от самоприсваивания вида s = s: иначе удалим свои же данные до копирования
    if (this == &other) {
        return *this;
    }

    // Сначала выделяем и заполняем новый массив — если new или копирование упадёт, старый стек не испортится
    T* new_data = new T[other._size];
    if (other._top != kEmptyTop) {
        for (size_t i = 0; i <= other._top; i++) {
            new_data[i] = other._data[i];
        }
    }

    delete[] _data;      // Удаляем старый массив
    _data = new_data;    // Подключаем новый массив
    _size = other._size; // Обновляем вместимость
    _top = other._top;   // Обновляем индекс вершины

    return *this; // Возвращаем ссылку на текущий объект для цепочек вида a = b = c
}

template <typename T>
void TStackOnMass<T>::push(const T& elem) {
    // Нельзя положить элемент, если место в массиве закончилось
    if (is_full()) {
        throw std::overflow_error("Stack is full, impossible to push");
    }

    // Если стек был пуст, первый элемент встаёт на индекс 0; иначе сдвигаем вершину на 1 вперёд
    _top = (_top == kEmptyTop) ? 0 : (_top + 1);
    _data[_top] = elem; // Записываем элемент в новую вершину
}

template <typename T>
T TStackOnMass<T>::pop() {
    // Нельзя снять элемент из пустого стека
    if (is_empty()) {
        throw std::underflow_error("Stack is empty, impossible to pop");
    }

    // Перемещаем верхний элемент в локальную переменную, чтобы вернуть его по значению
    T value = std::move(_data[_top]);
    // Если снимали элемент с индекса 0, стек стал пустым (_top = kEmptyTop); иначе сдвигаем вершину назад
    _top = (_top == 0) ? kEmptyTop : (_top - 1);
    return value;
}

template <typename T>
inline T& TStackOnMass<T>::top() const {
    // Смотреть вершину пустого стека нельзя
    if (is_empty()) {
        throw std::logic_error("Stack is empty, impossible to get top");
    }

    return _data[_top]; // Возвращаем ссылку на верхний элемент
}

template <typename T>
inline size_t TStackOnMass<T>::size() const noexcept {
    return _size; // Отдаём вместимость стека
}

template <typename T>
inline bool TStackOnMass<T>::is_empty() const noexcept {
    return _top == kEmptyTop; // Пуст тогда и только тогда, когда _top равен маркеру пустоты
}

template <typename T>
inline bool TStackOnMass<T>::is_full() const noexcept {
    // Полон, если не пуст и индекс вершины + 1 равен размеру массива (например, при _size=3 вершина на индексе 2)
    return _top != kEmptyTop && (_top + 1) == _size;
}