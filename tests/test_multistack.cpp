#include <gtest/gtest.h>
#include "../lib_multistack/multistack.h"
#include "../tests/parameters.h"

#ifdef MULTISTACK_TESTS

TEST(ClassMultiStack, can_create_with_valid_arguments) {
  MultiStack<int> ms(3, 14);

  EXPECT_EQ(ms.stack_count(), 3u);
  EXPECT_EQ(ms.total_size(), 14u);
  EXPECT_TRUE(ms.is_empty(0));
  EXPECT_TRUE(ms.is_empty(1));
  EXPECT_TRUE(ms.is_empty(2));
  EXPECT_THROW(ms.top(0), std::logic_error);
}

TEST(ClassMultiStack, can_throw_on_invalid_dimensions) {
  EXPECT_THROW(MultiStack<int>(0, 10), std::invalid_argument);
  EXPECT_THROW(MultiStack<int>(4, 3), std::invalid_argument);
}

TEST(ClassMultiStack, can_push_and_pop_in_lifo_order) {
  MultiStack<int> ms(3, 14);

  ms.push(0, 3);
  ms.push(0, 7);
  ms.push(2, 4);
  ms.push(2, 9);

  EXPECT_EQ(ms.top(0), 7);
  EXPECT_EQ(ms.top(2), 9);
  EXPECT_EQ(ms.pop(0), 7);
  EXPECT_EQ(ms.pop(0), 3);
  EXPECT_TRUE(ms.is_empty(0));
  EXPECT_EQ(ms.pop(2), 9);
  EXPECT_EQ(ms.pop(2), 4);
}

TEST(ClassMultiStack, can_repack_when_local_stack_is_full_but_global_space_exists) {
  MultiStack<int> ms(3, 14);

  ms.push(0, 3);
  ms.push(2, 4);
  ms.push(2, 9);
  ms.push(2, 8);
  ms.push(2, 4);
  ms.push(2, 5);

  EXPECT_EQ(ms.size(2), 5u);
  EXPECT_EQ(ms.top(2), 5);
  EXPECT_EQ(ms.top(0), 3);
}

TEST(ClassMultiStack, can_throw_on_global_overflow) {
  MultiStack<int> ms(2, 4);

  ms.push(0, 1);
  ms.push(0, 2);
  ms.push(1, 3);
  ms.push(1, 4);

  EXPECT_THROW(ms.push(0, 5), std::overflow_error);
}

TEST(ClassMultiStack, can_throw_on_pop_and_top_from_empty_stack) {
  MultiStack<int> ms(2, 6);

  EXPECT_THROW(ms.pop(1), std::underflow_error);
  EXPECT_THROW(ms.top(1), std::logic_error);
}

TEST(ClassMultiStack, can_throw_on_invalid_stack_index) {
  MultiStack<int> ms(2, 6);

  EXPECT_THROW(ms.push(2, 10), std::out_of_range);
  EXPECT_THROW(ms.pop(2), std::out_of_range);
  EXPECT_THROW(ms.top(2), std::out_of_range);
}

#endif
