// Copyright 2026 eldargm1

#include <gtest/gtest.h>

#include <string>
#include <utility>

#include "../lib_singly_linked_list/singly_linked_list.h"
#include "../tests/parameters.h"

#ifdef SINGLY_LINKED_LIST_TESTS

TEST(ClassSinglyLinkedList, BasicPushPopAndEmpty) {
    SinglyLinkedList<int> l;
    EXPECT_TRUE(l.is_empty());
    EXPECT_EQ(l.size(), 0u);
    EXPECT_THROW(l.pop_front(), std::underflow_error);
    EXPECT_THROW(l.pop_back(), std::underflow_error);

    l.push_back(1);
    l.push_back(2);
    l.push_front(0);
    EXPECT_EQ(l.size(), 3u);
    EXPECT_EQ(l.pop_front(), 0);
    EXPECT_EQ(l.pop_back(), 2);
    EXPECT_EQ(l.pop_front(), 1);
    EXPECT_TRUE(l.is_empty());
}

TEST(ClassSinglyLinkedList, InsertAndEraseByIndex) {
    SinglyLinkedList<int> l;
    l.insert(2, size_t{ 0 });
    l.insert(1, size_t{ 0 });
    l.insert(3, 2);
    EXPECT_EQ(l.erase(1), 2);
    EXPECT_EQ(l.size(), 2u);
    EXPECT_THROW(l.insert(9, 5), std::out_of_range);
    EXPECT_THROW(l.erase(5), std::out_of_range);
}

TEST(ClassSinglyLinkedList, InsertEraseAndFindByNode) {
    SinglyLinkedList<int> l;
    l.push_back(1);
    l.push_back(3);
    l.insert(2, l.find(3));
    EXPECT_NE(l.find(2), nullptr);
    EXPECT_EQ(l.find(99), nullptr);
    EXPECT_EQ(l.erase(l.find(2)), 2);

    SinglyLinkedList<int> other;
    other.push_back(7);
    EXPECT_THROW(l.insert(5, nullptr), std::invalid_argument);
    EXPECT_THROW(l.erase(other.find(7)), std::invalid_argument);
}

TEST(ClassSinglyLinkedList, CopyAndMoveSemantics) {
    SinglyLinkedList<int> a;
    a.push_back(1);
    a.push_back(2);

    SinglyLinkedList<int> copy(a);
    a.pop_front();
    EXPECT_EQ(copy.pop_front(), 1);
    EXPECT_EQ(copy.pop_front(), 2);

    a.push_back(3);
    SinglyLinkedList<int> assigned;
    assigned = a;
    assigned = assigned;
    EXPECT_EQ(assigned.pop_front(), 2);

    SinglyLinkedList<int> moved(std::move(assigned));
    EXPECT_TRUE(assigned.is_empty());
    EXPECT_EQ(moved.pop_front(), 3);

    assigned = std::move(moved);
    EXPECT_TRUE(moved.is_empty());
    EXPECT_EQ(assigned.size(), 0u);
}

TEST(ClassSinglyLinkedList, StringsAndScale) {
    SinglyLinkedList<std::string> s;
    s.push_back("a");
    s.push_back("b");
    EXPECT_NE(s.find("b"), nullptr);
    EXPECT_EQ(s.pop_front(), "a");

    SinglyLinkedList<int> big;
    for (int i = 0; i < 1000; ++i) {
        big.push_back(i);
    }
    EXPECT_EQ(big.size(), 1000u);
    EXPECT_EQ(big.pop_back(), 999);
}

#endif  // SINGLY_LINKED_LIST_TESTS