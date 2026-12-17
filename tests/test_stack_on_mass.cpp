#include <gtest/gtest.h>                      // Подключаем фреймворк GoogleTest (TEST, EXPECT_EQ, EXPECT_THROW и т.д.)
#include "../lib_stack_on_mass/stack_on_mass.h" // Подключаем заголовочный файл с реализацией стека на массиве TStackOnMass
#include "../tests/parameters.h"                // Общие настройки тестов и макросы включения/выключения наборов

#ifdef STACK_ON_MASS_TESTS // Компилируем эти тесты только если определён флаг STACK_ON_MASS_TESTS

// Проверяем конструктор по умолчанию: размер должен быть 1, стек пуст, top() на пустом кидает logic_error
TEST(ClassStackOnMass, can_create_with_default_constructor) {
    TStackOnMass<int> stack;

    EXPECT_THROW(stack.top(), std::logic_error); // Обращаться к вершине пустого стека нельзя
    EXPECT_EQ(stack.size(), 50u);                 // Вместимость по умолчанию — 1 элемент
    EXPECT_EQ(stack.is_empty(), true);           // Сразу после создания стек пуст (_top == kEmptyTop)
}

// Проверяем конструктор с заданным размером: вместимость равна 5, стек пуст
TEST(ClassStackOnMass, can_create_with_size_constructor) {
    TStackOnMass<int> stack(5);

    EXPECT_THROW(stack.top(), std::logic_error); // На пустом стеке top() недоступен
    EXPECT_EQ(stack.size(), 5u);                 // Размер массива задан как 5
    EXPECT_TRUE(stack.is_empty());               // Элементов пока нет
}

// Проверяем конструктор копирования на частично заполненном стеке (4 элемента из 5)
TEST(ClassStackOnMass, can_create_with_copy_constructor) {
    TStackOnMass<int> stack1(5);

    // Кладём 0, 1, 2, 3 (до stack1.size() - 1, то есть стек заполнен не до конца)
    for (size_t i = 0; i < stack1.size() - 1; i++) {
        stack1.push(static_cast<int>(i));
    }

    TStackOnMass<int> stack2(stack1); // Создаём глубокую копию stack1 со своим массивом

    EXPECT_EQ(stack2.top(), 3);      // На вершине должен быть последний добавленный элемент — 3
    EXPECT_EQ(stack2.size(), 5u);    // Вместимость сохраняется (5)
    EXPECT_FALSE(stack2.is_empty()); // Копия не пуста
    EXPECT_FALSE(stack2.is_full());  // И не заполнена до конца (4 элемента из 5)
}

// Проверяем добавление элементов push() до заполнения массива
TEST(ClassStackOnMass, can_push) {
    TStackOnMass<int> stack(5);

    // Кладём 0, 1, 2, 3, 4 — элемент 4 оказывается на вершине (_top == 4)
    for (size_t i = 0; i < stack.size(); i++) {
        stack.push(static_cast<int>(i));
    }

    EXPECT_EQ(stack.top(), 4);        // Вершина стека — последний положенный элемент (4)
    EXPECT_EQ(stack.is_full(), true); // Достигнута полная вместимость
    EXPECT_FALSE(stack.is_empty());   // Стек не пуст
    EXPECT_TRUE(stack.is_full());     // Повторная проверка состояния «полон»
}

// Проверяем снятие элементов pop() в обратном порядке LIFO (4, 3, 2, 1, 0) и опустошение стека
TEST(ClassStackOnMass, can_pop) {
    TStackOnMass<int> stack(5);

    for (size_t i = 0; i < stack.size(); i++) {
        stack.push(static_cast<int>(i));
    }

    // Снимаем элементы сверху вниз: последним зашёл 4, он же выходит первым
    for (int i = 4; i >= 0; i--) {
        EXPECT_EQ(stack.pop(), i);
    }

    EXPECT_THROW(stack.top(), std::logic_error); // После снятия всех элементов вершина недоступна
    EXPECT_TRUE(stack.is_empty());               // Стек снова пуст (_top вернулся в kEmptyTop)
}

// Проверяем, что при попытке push сверх вместимости массива кидается std::overflow_error
TEST(ClassStackOnMass, can_throw_when_push_to_full_stack) {
    TStackOnMass<int> stack(5);

    for (size_t i = 0; i < stack.size(); i++) {
        stack.push(static_cast<int>(i));
    }

    EXPECT_THROW(stack.push(5), std::overflow_error); // Свободных ячеек больше нет — ждём overflow_error
}

// Проверяем, что pop() на пустом стеке кидает std::underflow_error
TEST(ClassStackOnMass, can_throw_when_pop_from_empty_stack) {
    TStackOnMass<int> stack(5);

    EXPECT_THROW(stack.pop(), std::underflow_error); // Снимать нечего — стек пуст
}

// Проверяем, что top() на пустом стеке кидает std::logic_error
TEST(ClassStackOnMass, can_throw_when_top_from_empty_stack) {
    TStackOnMass<int> stack(5);

    EXPECT_THROW(stack.top(), std::logic_error); // Некорректное обращение к вершине пустого стека
}

// Проверяем переключение флагов is_empty() и is_full() до и после заполнения
TEST(ClassStackOnMass, can_check_is_empty_and_is_full) {
    TStackOnMass<int> stack(5);

    EXPECT_TRUE(stack.is_empty());  // Изначально пуст
    EXPECT_FALSE(stack.is_full());  // И не полон

    for (size_t i = 0; i < stack.size(); i++) {
        stack.push(static_cast<int>(i));
    }

    EXPECT_FALSE(stack.is_empty()); // После заполнения уже не пуст
    EXPECT_TRUE(stack.is_full());   // И заполнен до лимита
}

#endif