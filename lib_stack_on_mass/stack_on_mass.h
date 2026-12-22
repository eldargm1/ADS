// Copyright 2026 eldargm1

#ifndef LIB_STACK_ON_MASS_STACK_ON_MASS_H_
#define LIB_STACK_ON_MASS_STACK_ON_MASS_H_

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class TStackOnMass {
 public:
    explicit TStackOnMass(size_t size = 50);
    TStackOnMass(const TStackOnMass& other);

    ~TStackOnMass();

    TStackOnMass& operator=(const TStackOnMass& other);

    void push(const T& elem);
    T pop();

    T& top() const;
    size_t size() const noexcept;

    bool is_empty() const noexcept;
    bool is_full() const noexcept;

 private:
    static constexpr size_t kEmptyTop = static_cast<size_t>(-1);

    T* data_;
    size_t size_;
    size_t top_;
};

template <typename T>
TStackOnMass<T>::TStackOnMass(size_t size) {
    if (size == 0) {
        throw std::invalid_argument("Stack size must be greater than zero");
    }
    data_ = new T[size];
    size_ = size;
    top_ = kEmptyTop;
}

template <typename T>
TStackOnMass<T>::TStackOnMass(const TStackOnMass& other) {
    size_ = other.size_;
    top_ = other.top_;
    data_ = new T[size_];

    if (top_ != kEmptyTop) {
        for (size_t i = 0; i <= top_; ++i) {
            data_[i] = other.data_[i];
        }
    }
}

template <typename T>
TStackOnMass<T>::~TStackOnMass() {
    delete[] data_;
}

template <typename T>
TStackOnMass<T>& TStackOnMass<T>::operator=(const TStackOnMass& other) {
    if (this == &other) {
        return *this;
    }

    T* new_data = new T[other.size_];
    if (other.top_ != kEmptyTop) {
        for (size_t i = 0; i <= other.top_; ++i) {
            new_data[i] = other.data_[i];
        }
    }

    delete[] data_;
    data_ = new_data;
    size_ = other.size_;
    top_ = other.top_;

    return *this;
}

template <typename T>
void TStackOnMass<T>::push(const T& elem) {
    if (is_full()) {
        throw std::overflow_error("Stack is full, impossible to push");
    }

    top_ = (top_ == kEmptyTop) ? 0 : (top_ + 1);
    data_[top_] = elem;
}

template <typename T>
T TStackOnMass<T>::pop() {
    if (is_empty()) {
        throw std::underflow_error("Stack is empty, impossible to pop");
    }

    T value = std::move(data_[top_]);
    top_ = (top_ == 0) ? kEmptyTop : (top_ - 1);
    return value;
}

template <typename T>
T& TStackOnMass<T>::top() const {
    if (is_empty()) {
        throw std::logic_error("Stack is empty, impossible to get top");
    }

    return data_[top_];
}

template <typename T>
size_t TStackOnMass<T>::size() const noexcept {
    return size_;
}

template <typename T>
bool TStackOnMass<T>::is_empty() const noexcept {
    return top_ == kEmptyTop;
}

template <typename T>
bool TStackOnMass<T>::is_full() const noexcept {
    return top_ != kEmptyTop && (top_ + 1) == size_;
}

#endif  // LIB_STACK_ON_MASS_STACK_ON_MASS_H_
