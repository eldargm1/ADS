// Copyright 2026 eldargm1

#include <gtest/gtest.h>

#include "../lib_queue_on_mass/queue_on_mass.h"
#include "../tests/parameters.h"

#ifdef QUEUE_ON_MASS_TESTS

TEST(ClassQueueOnMass, can_create_with_default_constructor) {
    TQueueOnMass<int> queue;

    EXPECT_THROW(queue.front(), std::logic_error);
    EXPECT_EQ(queue.size(), 50u);
    EXPECT_EQ(queue.is_empty(), true);
}

TEST(ClassQueueOnMass, can_create_with_size_constructor) {
    TQueueOnMass<int> queue(5);

    EXPECT_THROW(queue.front(), std::logic_error);
    EXPECT_EQ(queue.size(), 5u);
    EXPECT_TRUE(queue.is_empty());
}

TEST(ClassQueueOnMass, can_create_with_copy_constructor) {
    TQueueOnMass<int> queue1(5);

    for (size_t i = 0; i < queue1.size(); ++i) {
        queue1.push(static_cast<int>(i));
    }

    TQueueOnMass<int> queue2(queue1);

    EXPECT_EQ(queue2.front(), 0);
    EXPECT_EQ(queue2.size(), 5u);
    EXPECT_FALSE(queue2.is_empty());
    EXPECT_TRUE(queue2.is_full());
}

TEST(ClassQueueOnMass, can_push) {
    TQueueOnMass<int> queue(5);

    for (size_t i = 0; i < queue.size(); ++i) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_EQ(queue.front(), 0);
    EXPECT_EQ(queue.is_full(), true);
    EXPECT_FALSE(queue.is_empty());
    EXPECT_TRUE(queue.is_full());
}

TEST(ClassQueueOnMass, can_pop) {
    TQueueOnMass<int> queue(5);

    for (size_t i = 0; i < queue.size(); ++i) {
        queue.push(static_cast<int>(i));
    }

    for (size_t i = 0; i < queue.size(); ++i) {
        EXPECT_EQ(queue.pop(), static_cast<int>(i));
    }

    EXPECT_THROW(queue.front(), std::logic_error);
    EXPECT_TRUE(queue.is_empty());
}

TEST(ClassQueueOnMass, can_push_and_pop) {
    TQueueOnMass<int> queue(5);

    for (size_t i = 0; i < queue.size(); ++i) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_EQ(queue.pop(), 0);
    EXPECT_EQ(queue.front(), 1);

    queue.push(5);

    EXPECT_EQ(queue.front(), 1);
    EXPECT_EQ(queue.pop(), 1);
    EXPECT_EQ(queue.front(), 2);
}

TEST(ClassQueueOnMass, can_push_and_pop_with_wrap_around) {
    TQueueOnMass<int> queue(5);

    for (size_t i = 0; i < queue.size(); ++i) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_EQ(queue.pop(), 0);
    EXPECT_EQ(queue.pop(), 1);

    queue.push(5);
    queue.push(6);

    EXPECT_EQ(queue.front(), 2);
    EXPECT_EQ(queue.pop(), 2);
    EXPECT_EQ(queue.front(), 3);
}

TEST(ClassQueueOnMass, can_throw_when_push_to_full_queue) {
    TQueueOnMass<int> queue(5);

    for (size_t i = 0; i < queue.size(); ++i) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_THROW(queue.push(5), std::overflow_error);
}

TEST(ClassQueueOnMass, can_throw_when_pop_from_empty_queue) {
    TQueueOnMass<int> queue(5);

    EXPECT_THROW(queue.pop(), std::underflow_error);
}

TEST(ClassQueueOnMass, can_throw_when_front_from_empty_queue) {
    TQueueOnMass<int> queue(5);

    EXPECT_THROW(queue.front(), std::logic_error);
}

TEST(ClassQueueOnMass, can_check_is_empty_and_is_full) {
    TQueueOnMass<int> queue(5);

    EXPECT_TRUE(queue.is_empty());
    EXPECT_FALSE(queue.is_full());

    for (size_t i = 0; i < queue.size(); ++i) {
        queue.push(static_cast<int>(i));
    }

    EXPECT_FALSE(queue.is_empty());
    EXPECT_TRUE(queue.is_full());
}

#endif  // QUEUE_ON_MASS_TESTS