#include <gtest/gtest.h>                    // Подключаем фреймворк GoogleTest (TEST, EXPECT_EQ, EXPECT_THROW и т.д.)
#include "../lib_queue_on_mass/queue_on_mass.h" // Подключаем заголовочный файл с реализацией кольцевой очереди TQueueOnMass
#include "../tests/parameters.h"              // Общие настройки тестов и макросы включения/выключения наборов

#ifdef QUEUE_ON_MASS_TESTS // Компилируем эти тесты только если определён флаг QUEUE_ON_MASS_TESTS

// Проверяем конструктор по умолчанию: размер должен быть 1, очередь пуста, front() на пустой кидает logic_error
TEST(ClassQueueOnMass, can_create_with_default_constructor) {
    TQueueOnMass<int> queue;

    EXPECT_THROW(queue.front(), std::logic_error); // Смотреть первый элемент в пустой очереди нельзя
    EXPECT_EQ(queue.size(), 50u);                   // Вместимость по умолчанию — 1 элемент
    EXPECT_EQ(queue.is_empty(), true);             // Сразу после создания очередь пуста
}

// Проверяем конструктор с заданным размером: вместимость равна 5, очередь пуста
TEST(ClassQueueOnMass, can_create_with_size_constructor) {
    TQueueOnMass<int> queue(5);

    EXPECT_THROW(queue.front(), std::logic_error); // В пустой очереди front() недоступен
    EXPECT_EQ(queue.size(), 5u);                   // Вместимость массива задана как 5
    EXPECT_TRUE(queue.is_empty());                 // Элементов пока нет (_count == 0)
}

// Проверяем конструктор копирования: queue2 получает копию элементов, размер и состояния queue1
TEST(ClassQueueOnMass, can_create_with_copy_constructor) {
    TQueueOnMass<int> queue1(5);

    // Заполняем queue1 элементами 0, 1, 2, 3, 4
    for (size_t i = 0; i < queue1.size(); i++) {
        queue1.push(static_cast<int>(i));
    }

    TQueueOnMass<int> queue2(queue1); // Создаём глубокую копию queue1 (свой буфер и корректный обход по модулю)

    EXPECT_EQ(queue2.front(), 0);      // Первый элемент в копии тоже 0 (FIFO сохранился)
    EXPECT_EQ(queue2.size(), 5u);      // Вместимость совпадает
    EXPECT_FALSE(queue2.is_empty());   // Копия не пуста
    EXPECT_TRUE(queue2.is_full());     // Копия заполнена до лимита 5
}

// Проверяем добавление элементов push() до заполнения массива
TEST(ClassQueueOnMass, can_push) {
    TQueueOnMass<int> queue(5);

    for (size_t i = 0; i < queue.size(); i++) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_EQ(queue.front(), 0);       // В начале очереди по-прежнему самый первый добавленный элемент (0)
    EXPECT_EQ(queue.is_full(), true);  // Очередь заполнена (_count == _size)
    EXPECT_FALSE(queue.is_empty());    // Очередь не пуста
    EXPECT_TRUE(queue.is_full());      // Повторная проверка состояния «полная»
}

// Проверяем извлечение элементов pop() в порядке FIFO (0, 1, 2, 3, 4) и опустошение очереди
TEST(ClassQueueOnMass, can_pop) {
    TQueueOnMass<int> queue(5);

    for (size_t i = 0; i < queue.size(); i++) {
        queue.push(static_cast<int>(i));
    }

    // Достаём элементы — должны выходить в том же порядке, в каком заходили
    for (size_t i = 0; i < queue.size(); i++) {
        EXPECT_EQ(queue.pop(), static_cast<int>(i));
    }

    EXPECT_THROW(queue.front(), std::logic_error); // После полного опустошения front() снова кидает исключение
    EXPECT_TRUE(queue.is_empty());                 // Очередь стала пустой
}

// Проверяем чередование push и pop на заполненной очереди
TEST(ClassQueueOnMass, can_push_and_pop) {
    TQueueOnMass<int> queue(5);

    for (size_t i = 0; i < queue.size(); i++) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_EQ(queue.pop(), 0); // Забрали 0 — освободилось место, впереди теперь 1
    EXPECT_EQ(queue.front(), 1);

    queue.push(5); // Добавили 5 (индекс _back завернулся через конец массива по % _size)

    EXPECT_EQ(queue.front(), 1); // В начале всё ещё 1
    EXPECT_EQ(queue.pop(), 1);   // Забрали 1
    EXPECT_EQ(queue.front(), 2); // Следующий на выход — 2
}

// Проверяем заворот индексов по кругу (wrap-around): после pop спереди дописываем элементы в конец
TEST(ClassQueueOnMass, can_push_and_pop_with_wrap_around) {
    TQueueOnMass<int> queue(5);

    for (size_t i = 0; i < queue.size(); i++) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_EQ(queue.pop(), 0); // Убрали 0 (_front сдвинулся)
    EXPECT_EQ(queue.pop(), 1); // Убрали 1 (_front сдвинулся ещё)

    queue.push(5); // Пишем 5 в освободившиеся ячейки с заворотом через конец массива
    queue.push(6); // Пишем 6

    EXPECT_EQ(queue.front(), 2); // Первый элемент в очереди теперь 2
    EXPECT_EQ(queue.pop(), 2);   // Забрали 2
    EXPECT_EQ(queue.front(), 3); // Следующий на выход — 3
}

// Проверяем, что при попытке push в уже заполненный массив кидается std::overflow_error
TEST(ClassQueueOnMass, can_throw_when_push_to_full_queue) {
    TQueueOnMass<int> queue(5);

    for (size_t i = 0; i < queue.size(); i++) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_THROW(queue.push(5), std::overflow_error); // Места в буфере больше нет — ждём overflow_error
}

// Проверяем, что pop() на пустой очереди кидает std::underflow_error
TEST(ClassQueueOnMass, can_throw_when_pop_from_empty_queue) {
    TQueueOnMass<int> queue(5);

    EXPECT_THROW(queue.pop(), std::underflow_error); // Нечего доставать из пустой очереди
}

// Проверяем, что front() на пустой очереди кидает std::logic_error
TEST(ClassQueueOnMass, can_throw_when_front_from_empty_queue) {
    TQueueOnMass<int> queue(5);

    EXPECT_THROW(queue.front(), std::logic_error); // Некорректное обращение к первому элементу пустой очереди
}

// Проверяем переключение флагов is_empty() и is_full() до заполнения и после заполнения
TEST(ClassQueueOnMass, can_check_is_empty_and_is_full) {
    TQueueOnMass<int> queue(5);

    EXPECT_TRUE(queue.is_empty());  // Сначала пуста (_count == 0)
    EXPECT_FALSE(queue.is_full());  // И не заполнена

    for (size_t i = 0; i < queue.size(); i++) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_FALSE(queue.is_empty()); // После заполнения уже не пуста
    EXPECT_TRUE(queue.is_full());   // И заполнена (_count == _size)
}

#endif