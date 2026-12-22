// Copyright 2026 eldargm1

#include <gtest/gtest.h>

#include "../lib_stack_on_list/stack_on_list.h"
#include "../tests/parameters.h"

#ifdef STACK_ON_LIST_TESTS

TEST(ClassStackOnList, can_create_with_default_constructor) {
    TStackOnList<int> stack;

    EXPECT_THROW(stack.top(), std::logic_error);
    EXPECT_EQ(stack.size(), 50u);
    EXPECT_EQ(stack.is_empty(), true);
}

TEST(ClassStackOnList, can_create_with_size_constructor) {
    TStackOnList<int> stack(5);

    EXPECT_THROW(stack.top(), std::logic_error);
    EXPECT_EQ(stack.size(), 5u);
    EXPECT_TRUE(stack.is_empty());
}

TEST(ClassStackOnList, can_create_with_copy_constructor) {
    TStackOnList<int> stack1(5);

    for (size_t i = 0; i < stack1.size() - 1; ++i) {
        stack1.push(static_cast<int>(i));
    }

    TStackOnList<int> stack2(stack1);

    EXPECT_EQ(stack2.top(), 3);
    EXPECT_EQ(stack2.size(), 5u);
    EXPECT_FALSE(stack2.is_empty());
    EXPECT_FALSE(stack2.is_full());
}

TEST(ClassStackOnList, can_push) {
    TStackOnList<int> stack(5);

    for (size_t i = 0; i < stack.size(); ++i) {
        stack.push(static_cast<int>(i));
    }

    EXPECT_EQ(stack.top(), 4);
    EXPECT_EQ(stack.is_full(), true);
    EXPECT_FALSE(stack.is_empty());
    EXPECT_TRUE(stack.is_full());
}

TEST(ClassStackOnList, can_pop) {
    TStackOnList<int> stack(5);

    for (size_t i = 0; i < stack.size(); ++i) {
        stack.push(static_cast<int>(i));
    }

    for (int i = 4; i >= 0; --i) {
        EXPECT_EQ(stack.pop(), i);
    }

    EXPECT_THROW(stack.top(), std::logic_error);
    EXPECT_TRUE(stack.is_empty());
}

TEST(ClassStackOnList, can_throw_when_push_to_full_stack) {
    TStackOnList<int> stack(5);

    for (size_t i = 0; i < stack.size(); ++i) {
        stack.push(static_cast<int>(i));
    }

    EXPECT_THROW(stack.push(5), std::overflow_error);
}

TEST(ClassStackOnList, can_throw_when_pop_from_empty_stack) {
    TStackOnList<int> stack(5);

    EXPECT_THROW(stack.pop(), std::underflow_error);
}

TEST(ClassStackOnList, can_throw_when_top_from_empty_stack) {
    TStackOnList<int> stack(5);

    EXPECT_THROW(stack.top(), std::logic_error);
}

TEST(ClassStackOnList, can_check_is_empty_and_is_full) {
    TStackOnList<int> stack(5);

    EXPECT_TRUE(stack.is_empty());
    EXPECT_FALSE(stack.is_full());

    for (size_t i = 0; i < stack.size(); ++i) {
        stack.push(static_cast<int>(i));
    }

    EXPECT_FALSE(stack.is_empty());
    EXPECT_TRUE(stack.is_full());
}

#endif  // STACK_ON_LIST_TESTS