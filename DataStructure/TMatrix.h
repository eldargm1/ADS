#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include "DataStructure/TMathVector.h"

template <typename T>
class TMatrix : public TMathVector<TMathVector<T>> {
 public:
  using Base = TMathVector<TMathVector<T>>;
  using Base::size;
  using Base::operator[];
  using Base::operator==;
  using Base::operator!=;

  TMatrix() : Base(0) {}

  explicit TMatrix(size_t n) : Base(n) {
    for (size_t i = 0; i < n; ++i) {
      (*this)[i] = TMathVector<T>(n);
    }
  }

  TMatrix(const TMatrix& other) : Base(other) {}

  TMatrix(TMatrix&& other) noexcept : Base(std::move(other)) {}

  TMatrix& operator=(const TMatrix& other) {
    Base::operator=(other);
    return *this;
  }

  TMatrix& operator=(TMatrix&& other) noexcept {
    Base::operator=(std::move(other));
    return *this;
  }

  TMatrix operator+(const TMatrix& other) const {
    if (size() != other.size()) {
      throw std::invalid_argument("TMatrix::operator+: matrix sizes do not match");
    }
    const size_t n = size();
    TMatrix result(n);
    for (size_t i = 0; i < n; ++i) {
      result[i] = (*this)[i] + other[i];
    }
    return result;
  }

  TMatrix operator-(const TMatrix& other) const {
    if (size() != other.size()) {
      throw std::invalid_argument("TMatrix::operator-: matrix sizes do not match");
    }
    const size_t n = size();
    TMatrix result(n);
    for (size_t i = 0; i < n; ++i) {
      result[i] = (*this)[i] - other[i];
    }
    return result;
  }

  TMatrix operator*(const TMatrix& other) const {
    if (size() != other.size()) {
      throw std::invalid_argument("TMatrix::operator*: matrix sizes do not match");
    }
    const size_t n = size();
    TMatrix result(n);
    for (size_t i = 0; i < n; ++i) {
      for (size_t j = 0; j < n; ++j) {
        T sum = T();
        for (size_t k = 0; k < n; ++k) {
          sum += (*this)[i][k] * other[k][j];
        }
        result[i][j] = sum;
      }
    }
    return result;
  }
};
