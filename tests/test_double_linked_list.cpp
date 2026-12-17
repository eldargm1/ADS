#include <gtest/gtest.h>
#include <stdexcept>
#include <utility>
#include "../lib_double_linked_list/double_linked_list.h"

TEST(DLinkedListTest, push_and_pop_operations) {
  DLinkedList<int> list;
  EXPECT_TRUE(list.is_empty());
  EXPECT_EQ(list.size(), 0u);

  list.push_back(20);
  list.push_front(10);
  list.push_back(30);

  EXPECT_FALSE(list.is_empty());
  EXPECT_EQ(list.size(), 3u);
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(list.back(), 30);

  EXPECT_EQ(list.pop_front(), 10);
  EXPECT_EQ(list.pop_back(), 30);
  EXPECT_EQ(list.size(), 1u);
  EXPECT_EQ(list.front(), 20);
  EXPECT_EQ(list.back(), 20);

  EXPECT_EQ(list.pop_front(), 20);
  EXPECT_TRUE(list.is_empty());
  EXPECT_THROW(list.pop_front(), std::underflow_error);
  EXPECT_THROW(list.pop_back(), std::underflow_error);
}

TEST(DLinkedListTest, insert_erase_and_find) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(3);
  list.insert(2, 1);

  EXPECT_EQ(list.size(), 3u);
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 3);
  EXPECT_NE(list.find(2), nullptr);
  EXPECT_EQ(list.find(99), nullptr);

  EXPECT_EQ(list.erase(1), 2);
  EXPECT_EQ(list.size(), 2u);
  EXPECT_EQ(list.find(2), nullptr);
  EXPECT_THROW(list.insert(5, 10), std::out_of_range);
  EXPECT_THROW(list.erase(10), std::out_of_range);
}

TEST(DLinkedListTest, copy_and_move_semantics) {
  DLinkedList<int> original;
  original.push_back(1);
  original.push_back(2);
  original.push_back(3);

  DLinkedList<int> copied(original);
  EXPECT_EQ(copied.size(), 3u);
  EXPECT_EQ(copied.front(), 1);
  EXPECT_EQ(copied.back(), 3);

  DLinkedList<int> moved(std::move(copied));
  EXPECT_EQ(moved.size(), 3u);
  EXPECT_EQ(moved.front(), 1);
  EXPECT_EQ(moved.back(), 3);
  EXPECT_TRUE(copied.is_empty());

  DLinkedList<int> assigned;
  assigned = original;
  EXPECT_EQ(assigned.size(), 3u);
  EXPECT_EQ(assigned.back(), 3);
}

TEST(DLinkedListIteratorTest, dereference_modify_and_equality) {
  DLinkedList<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);

  auto it1 = list.begin();
  auto it2 = list.begin();
  EXPECT_TRUE(it1 == it2);
  EXPECT_FALSE(it1 != it2);

  *it1 = 15;
  EXPECT_EQ(list.front(), 15);
  EXPECT_EQ(*it1, 15);

  auto it3 = list.end();
  it3 = it1;
  EXPECT_TRUE(it1 == it3);
  EXPECT_EQ(*it3, 15);
}

TEST(DLinkedListIteratorTest, forward_and_backward_operators) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);
  list.push_back(4);

  auto it = list.begin();
  EXPECT_EQ(*it, 1);

  auto prev_post_inc = it++;
  EXPECT_EQ(*prev_post_inc, 1);
  EXPECT_EQ(*it, 2);

  ++it;
  EXPECT_EQ(*it, 3);

  it += 1;
  EXPECT_EQ(*it, 4);

  EXPECT_EQ(*(it - 2), 2);
  EXPECT_EQ(*(list.begin() + 2), 3);

  auto prev_post_dec = it--;
  EXPECT_EQ(*prev_post_dec, 4);
  EXPECT_EQ(*it, 3);

  --it;
  EXPECT_EQ(*it, 2);

  it -= 1;
  EXPECT_EQ(*it, 1);

  EXPECT_EQ(*(it + 3), 4);
  EXPECT_EQ(it + 4, list.end());
  EXPECT_EQ(--list.end(), ++(++(++list.begin())));
}
