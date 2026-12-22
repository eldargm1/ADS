// Copyright 2026 eldargm1

#ifndef LIB_STACK_ON_LIST_STACK_ON_LIST_H_
#define LIB_STACK_ON_LIST_STACK_ON_LIST_H_

#include <cstddef>
#include <stdexcept>

#include "../lib_singly_linked_list/singly_linked_list.h"

template <typename T>
class TStackOnList {
 public:
    explicit TStackOnList(size_t size = 50);
    TStackOnList(const TStackOnList& other);

    ~TStackOnList() = default;

    void push(const T& elem);
    T pop();

    T& top() const;
    size_t size() const noexcept;

    bool is_empty() const noexcept;
    bool is_full() const noexcept;

 private:
    SinglyLinkedList<T> data_;
    size_t size_;
};

template <typename T>
TStackOnList<T>::TStackOnList(size_t size) : data_(), size_(size) {}

template <typename T>
TStackOnList<T>::TStackOnList(const TStackOnList& other)
    : data_(other.data_), size_(other.size_) {
}

template <typename T>
void TStackOnList<T>::push(const T& elem) {
    if (is_full()) {
        throw std::overflow_error("Stack is full, impossible to push");
    }

    data_.push_front(elem);
}

template <typename T>
T TStackOnList<T>::pop() {
    if (is_empty()) {
        throw std::underflow_error("Stack is empty, impossible to pop");
    }

    return data_.pop_front();
}

template <typename T>
T& TStackOnList<T>::top() const {
    if (is_empty()) {
        throw std::logic_error("Stack is empty, impossible to get top");
    }

    return data_.top();
}

template <typename T>
size_t TStackOnList<T>::size() const noexcept {
    return size_;
}

template <typename T>
bool TStackOnList<T>::is_empty() const noexcept {
    return data_.is_empty();
}

template <typename T>
bool TStackOnList<T>::is_full() const noexcept {
    return size_ == data_.size();
}

#endif  // LIB_STACK_ON_LIST_STACK_ON_LIST_H_
