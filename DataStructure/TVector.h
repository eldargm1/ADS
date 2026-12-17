#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class TVector {
 protected:
  T* data_;
  size_t size_;
  size_t capacity_;

 public:
  explicit TVector(size_t size = 0)
      : data_(size > 0 ? new T[size]() : nullptr),
        size_(size),
        capacity_(size) {}

  TVector(const TVector& other)
      : data_(other.capacity_ > 0 ? new T[other.capacity_]() : nullptr),
        size_(other.size_),
        capacity_(other.capacity_) {
    for (size_t i = 0; i < size_; ++i) {
      data_[i] = other.data_[i];
    }
  }

  TVector(TVector&& other) noexcept
      : data_(other.data_),
        size_(other.size_),
        capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  virtual ~TVector() {
    delete[] data_;
  }

  TVector& operator=(const TVector& other) {
    if (this != &other) {
      T* new_data = other.capacity_ > 0 ? new T[other.capacity_]() : nullptr;
      for (size_t i = 0; i < other.size_; ++i) {
        new_data[i] = other.data_[i];
      }
      delete[] data_;
      data_ = new_data;
      size_ = other.size_;
      capacity_ = other.capacity_;
    }
    return *this;
  }

  TVector& operator=(TVector&& other) noexcept {
    if (this != &other) {
      delete[] data_;
      data_ = other.data_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.data_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  size_t size() const noexcept { return size_; }
  size_t capacity() const noexcept { return capacity_; }
  bool empty() const noexcept { return size_ == 0; }

  T& operator[](size_t index) { return data_[index]; }
  const T& operator[](size_t index) const { return data_[index]; }

  T& at(size_t index) {
    if (index >= size_) {
      throw std::out_of_range("TVector::at: index out of range");
    }
    return data_[index];
  }

  const T& at(size_t index) const {
    if (index >= size_) {
      throw std::out_of_range("TVector::at: index out of range");
    }
    return data_[index];
  }

  void resize(size_t new_size) {
    if (new_size > capacity_) {
      reserve(new_size);
    }
    for (size_t i = size_; i < new_size; ++i) {
      data_[i] = T();
    }
    size_ = new_size;
  }

  void reserve(size_t new_capacity) {
    if (new_capacity <= capacity_) {
      return;
    }
    T* new_data = new T[new_capacity]();
    for (size_t i = 0; i < size_; ++i) {
      new_data[i] = std::move(data_[i]);
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
  }

  void shrink_to_fit() {
    if (capacity_ == size_) {
      return;
    }
    T* new_data = size_ > 0 ? new T[size_]() : nullptr;
    for (size_t i = 0; i < size_; ++i) {
      new_data[i] = std::move(data_[i]);
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = size_;
  }
};
