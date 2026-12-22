// Copyright 2026 eldargm1

#ifndef LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
#define LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_

#include <cstddef>
#include <stdexcept>

#include "../lib_singly_linked_list/singly_linked_list.h"

template <typename T>
class TQueueOnList {
 public:
    explicit TQueueOnList(size_t size = 50);
    TQueueOnList(const TQueueOnList& other);

    ~TQueueOnList() = default;

    void push(const T& element);
    T pop();

    T& front();
    size_t size() const noexcept;

    bool is_empty() const noexcept;
    bool is_full() const noexcept;

 private:
    SinglyLinkedList<T> data_;
    size_t size_;
};

template <typename T>
TQueueOnList<T>::TQueueOnList(size_t size) : data_(), size_(size) {}

template <typename T>
TQueueOnList<T>::TQueueOnList(const TQueueOnList& other)
    : data_(other.data_), size_(other.size_) {
}

template <typename T>
void TQueueOnList<T>::push(const T& element) {
    if (is_full()) {
        throw std::overflow_error("Queue is full, impossible to push");
    }

    data_.push_back(element);
}

template <typename T>
T TQueueOnList<T>::pop() {
    if (is_empty()) {
        throw std::underflow_error("Queue is empty, impossible to pop");
    }

    return data_.pop_front();
}

template <typename T>
size_t TQueueOnList<T>::size() const noexcept {
    return size_;
}

template <typename T>
T& TQueueOnList<T>::front() {
    if (is_empty()) {
        throw std::logic_error("Queue is empty, impossible to get front");
    }

    return data_.top();
}

template <typename T>
bool TQueueOnList<T>::is_empty() const noexcept {
    return data_.is_empty();
}

template <typename T>
bool TQueueOnList<T>::is_full() const noexcept {
    return data_.size() == size_;
}

#endif  // LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
