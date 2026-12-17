#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class TStackOnMass {
  static constexpr size_t kEmptyTop = static_cast<size_t>(-1);

  T* _data;
  size_t _size;
  size_t _top;

 public:
  explicit TStackOnMass(size_t size = 1);
  TStackOnMass(const TStackOnMass& other);

  ~TStackOnMass();

  TStackOnMass& operator=(const TStackOnMass& other);

  void push(const T& elem);
  T pop();

  inline T& top() const;
  inline size_t size() const noexcept;

  inline bool is_empty() const noexcept;
  inline bool is_full() const noexcept;
};

template <typename T>
TStackOnMass<T>::TStackOnMass(size_t size) {
  if (size == 0) {
    throw std::invalid_argument("Stack size must be greater than zero");
  }
  _data = new T[size];
  _size = size;
  _top = kEmptyTop;
}

template <typename T>
TStackOnMass<T>::TStackOnMass(const TStackOnMass& other) {
  _size = other._size;
  _top = other._top;
  _data = new T[_size];

  if (_top != kEmptyTop) {
    for (size_t i = 0; i <= _top; i++) {
      _data[i] = other._data[i];
    }
  }
}

template <typename T>
TStackOnMass<T>::~TStackOnMass() {
  delete[] _data;
}

template <typename T>
TStackOnMass<T>& TStackOnMass<T>::operator=(const TStackOnMass& other) {
  if (this == &other) {
    return *this;
  }

  T* new_data = new T[other._size];
  if (other._top != kEmptyTop) {
    for (size_t i = 0; i <= other._top; i++) {
      new_data[i] = other._data[i];
    }
  }

  delete[] _data;
  _data = new_data;
  _size = other._size;
  _top = other._top;

  return *this;
}

template <typename T>
void TStackOnMass<T>::push(const T& elem) {
  if (is_full()) {
    throw std::overflow_error("Stack is full, impossible to push");
  }

  _top = (_top == kEmptyTop) ? 0 : (_top + 1);
  _data[_top] = elem;
}

template <typename T>
T TStackOnMass<T>::pop() {
  if (is_empty()) {
    throw std::underflow_error("Stack is empty, impossible to pop");
  }

  T value = std::move(_data[_top]);
  _top = (_top == 0) ? kEmptyTop : (_top - 1);
  return value;
}

template <typename T>
inline T& TStackOnMass<T>::top() const {
  if (is_empty()) {
    throw std::logic_error("Stack is empty, impossible to get top");
  }

  return _data[_top];
}

template <typename T>
inline size_t TStackOnMass<T>::size() const noexcept {
  return _size;
}

template <typename T>
inline bool TStackOnMass<T>::is_empty() const noexcept {
  return _top == kEmptyTop;
}

template <typename T>
inline bool TStackOnMass<T>::is_full() const noexcept {
  return _top != kEmptyTop && (_top + 1) == _size;
}
