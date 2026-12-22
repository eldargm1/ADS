// Copyright 2026 eldargm1

#ifndef LIB_QUEUE_ON_MASS_QUEUE_ON_MASS_H_
#define LIB_QUEUE_ON_MASS_QUEUE_ON_MASS_H_

#include <cstddef>
#include <stdexcept>

template <typename T>
class TQueueOnMass {
 public:
    explicit TQueueOnMass(size_t size = 50);
    TQueueOnMass(const TQueueOnMass& other);

    ~TQueueOnMass();

    void push(const T& element);
    T pop();

    T& front();
    size_t size() const noexcept;

    bool is_empty() const noexcept;
    bool is_full() const noexcept;

 private:
    T* data_;
    size_t size_;
    size_t count_;
    size_t front_;
    size_t back_;
};

template <typename T>
TQueueOnMass<T>::TQueueOnMass(size_t size)
    : data_(nullptr), size_(size), count_(0), front_(0), back_(0) {
    if (size_ == 0) {
        throw std::invalid_argument("Queue size must be greater than zero");
    }
    data_ = new T[size_];
}

template <typename T>
TQueueOnMass<T>::TQueueOnMass(const TQueueOnMass& other)
    : data_(nullptr),
    size_(other.size_),
    count_(other.count_),
    front_(other.front_),
    back_(other.back_) {
    data_ = new T[size_];

    size_t this_index = 0;
    size_t other_index = 0;
    for (size_t i = 0; i < count_; ++i) {
        this_index = (front_ + i) % size_;
        other_index = (other.front_ + i) % other.size_;
        data_[this_index] = other.data_[other_index];
    }
}

template <typename T>
TQueueOnMass<T>::~TQueueOnMass() {
    delete[] data_;
}

template <typename T>
void TQueueOnMass<T>::push(const T& element) {
    if (is_full()) {
        throw std::overflow_error("Queue is full, impossible to push");
    }

    data_[back_] = element;
    back_ = (back_ + 1) % size_;
    ++count_;
}

template <typename T>
T TQueueOnMass<T>::pop() {
    if (is_empty()) {
        throw std::underflow_error("Queue is empty, impossible to pop");
    }

    T popped = data_[front_];
    front_ = (front_ + 1) % size_;
    --count_;
    return popped;
}

template <typename T>
size_t TQueueOnMass<T>::size() const noexcept {
    return size_;
}

template <typename T>
T& TQueueOnMass<T>::front() {
    if (is_empty()) {
        throw std::logic_error("Queue is empty, impossible to get front");
    }

    return data_[front_];
}

template <typename T>
bool TQueueOnMass<T>::is_empty() const noexcept {
    return count_ == 0;
}

template <typename T>
bool TQueueOnMass<T>::is_full() const noexcept {
    return count_ == size_;
}

#endif  // LIB_QUEUE_ON_MASS_QUEUE_ON_MASS_H_
