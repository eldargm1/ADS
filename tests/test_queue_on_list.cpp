#include <gtest/gtest.h>                    // Подключаем фреймворк GoogleTest (TEST, EXPECT_EQ, EXPECT_THROW и т.д.)
#include "../lib_queue_on_list/queue_on_list.h" // Подключаем заголовочный файл с реализацией TQueueOnList
#include "../tests/parameters.h"              // Общие настройки тестов и макросы включения/выключения наборов

#ifdef QUEUE_ON_LIST_TESTS // Компилируем эти тесты только если определён флаг QUEUE_ON_LIST_TESTS

// Проверяем конструктор по умолчанию: размер должен быть 1, очередь пуста, front() на пустой кидает logic_error
TEST(ClassQueueOnList, can_create_with_default_constructor) {
    TQueueOnList<int> queue;

    EXPECT_THROW(queue.front(), std::logic_error); // Смотреть первый элемент в пустой очереди нельзя
    EXPECT_EQ(queue.size(), 50u);                   // Лимит вместимости по умолчанию — 1 элемент
    EXPECT_EQ(queue.is_empty(), true);             // Сразу после создания очередь пуста
}

// Проверяем конструктор с заданным размером: вместимость равна 5, очередь пуста
TEST(ClassQueueOnList, can_create_with_size_constructor) {
    TQueueOnList<int> queue(5);

    EXPECT_THROW(queue.front(), std::logic_error); // В пустой очереди front() недоступен
    EXPECT_EQ(queue.size(), 5u);                   // Вместимость задана как 5
    EXPECT_TRUE(queue.is_empty());                 // Элементов пока нет
}

// Проверяем конструктор копирования: queue2 получает копию элементов, размер и состояния queue1
TEST(ClassQueueOnList, can_create_with_copy_constructor) {
    TQueueOnList<int> queue1(5);

    // Заполняем queue1 элементами 0, 1, 2, 3, 4
    for (size_t i = 0; i < queue1.size(); i++) {
        queue1.push(static_cast<int>(i));
    }

    TQueueOnList<int> queue2(queue1); // Создаём копию queue1

    EXPECT_EQ(queue2.front(), 0);      // Первый элемент в копии тоже 0 (FIFO сохранился)
    EXPECT_EQ(queue2.size(), 5u);      // Лимит вместимости совпадает
    EXPECT_FALSE(queue2.is_empty());   // Копия не пуста
    EXPECT_TRUE(queue2.is_full());     // Копия заполнена до лимита 5
}

// Проверяем добавление элементов push() до заполнения лимита
TEST(ClassQueueOnList, can_push) {
    TQueueOnList<int> queue(5);

    for (size_t i = 0; i < queue.size(); i++) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_EQ(queue.front(), 0);       // В начале очереди по-прежнему самый первый добавленный элемент (0)
    EXPECT_EQ(queue.is_full(), true);  // Очередь заполнена
    EXPECT_FALSE(queue.is_empty());    // Очередь не пуста
    EXPECT_TRUE(queue.is_full());      // Повторная проверка состояния «полная»
}

// Проверяем извлечение элементов pop() в порядке FIFO (0, 1, 2, 3, 4) и опустошение очереди
TEST(ClassQueueOnList, can_pop) {
    TQueueOnList<int> queue(5);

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
TEST(ClassQueueOnList, can_push_and_pop) {
    TQueueOnList<int> queue(5);

    for (size_t i = 0; i < queue.size(); i++) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_EQ(queue.pop(), 0); // Забрали 0 — освободилось место, впереди теперь 1
    EXPECT_EQ(queue.front(), 1);

    queue.push(5); // Добавили 5 в конец очереди

    EXPECT_EQ(queue.front(), 1); // В начале всё ещё 1
    EXPECT_EQ(queue.pop(), 1);   // Забрали 1
    EXPECT_EQ(queue.front(), 2); // Следующий на выход — 2
}

// Проверяем многократное добавление и удаление после заполнения (аналог кольцевого сценария для интерфейса очереди)
TEST(ClassQueueOnList, can_push_and_pop_with_wrap_around) {
    TQueueOnList<int> queue(5);

    for (size_t i = 0; i < queue.size(); i++) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_EQ(queue.pop(), 0); // Убрали 0
    EXPECT_EQ(queue.pop(), 1); // Убрали 1

    queue.push(5); // Добавили 5
    queue.push(6); // Добавили 6

    EXPECT_EQ(queue.front(), 2); // Первый элемент в очереди теперь 2
    EXPECT_EQ(queue.pop(), 2);   // Забрали 2
    EXPECT_EQ(queue.front(), 3); // Следующий на выход — 3
}

// Проверяем, что при попытке push сверх заданного лимита кидается std::overflow_error
TEST(ClassQueueOnList, can_throw_when_push_to_full_queue) {
    TQueueOnList<int> queue(5);

    for (size_t i = 0; i < queue.size(); i++) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_THROW(queue.push(5), std::overflow_error); // Лимит 5 исчерпан — ждём overflow_error
}

// Проверяем, что pop() на пустой очереди кидает std::underflow_error
TEST(ClassQueueOnList, can_throw_when_pop_from_empty_queue) {
    TQueueOnList<int> queue(5);

    EXPECT_THROW(queue.pop(), std::underflow_error); // Нечего доставать из пустой очереди
}

// Проверяем, что front() на пустой очереди кидает std::logic_error
TEST(ClassQueueOnList, can_throw_when_front_from_empty_queue) {
    TQueueOnList<int> queue(5);

    EXPECT_THROW(queue.front(), std::logic_error); // Некорректное обращение к первому элементу пустой очереди
}

// Проверяем переключение флагов is_empty() и is_full() до заполнения и после заполнения
TEST(ClassQueueOnList, can_check_is_empty_and_is_full) {
    TQueueOnList<int> queue(5);

    EXPECT_TRUE(queue.is_empty());  // Сначала пуста
    EXPECT_FALSE(queue.is_full());  // И не заполнена

    for (size_t i = 0; i < queue.size(); i++) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_FALSE(queue.is_empty()); // После заполнения уже не пуста
    EXPECT_TRUE(queue.is_full());   // И заполнена до лимита
}

#endif