#pragma once

#include <cstddef>
#include <stdexcept>
#include "DataStructure/TVector.h"

template <typename T>
class TMathVector : public TVector<T> {
 public:
  using TVector<T>::TVector;
  using TVector<T>::size;
  using TVector<T>::operator[];

  TMathVector() : TVector<T>(0) {}

  explicit TMathVector(size_t size) : TVector<T>(size) {}

  TMathVector(const TVector<T>& vec) : TVector<T>(vec) {}

  TMathVector(const TMathVector& other) : TVector<T>(other) {}

  TMathVector(TMathVector&& other) noexcept : TVector<T>(std::move(other)) {}

  TMathVector& operator=(const TMathVector& other) {
    TVector<T>::operator=(other);
    return *this;
  }

  TMathVector& operator=(TMathVector&& other) noexcept {
    TVector<T>::operator=(std::move(other));
    return *this;
  }

  bool operator==(const TMathVector& other) const {
    if (size() != other.size()) {
      return false;
    }
    for (size_t i = 0; i < size(); ++i) {
      if (!((*this)[i] == other[i])) {
        return false;
      }
    }
    return true;
  }

  bool operator!=(const TMathVector& other) const {
    return !(*this == other);
  }

  TMathVector operator+(const TMathVector& other) const {
    if (size() != other.size()) {
      throw std::invalid_argument("TMathVector::operator+: vector sizes do not match");
    }
    TMathVector result(size());
    for (size_t i = 0; i < size(); ++i) {
      result[i] = (*this)[i] + other[i];
    }
    return result;
  }

  TMathVector operator-(const TMathVector& other) const {
    if (size() != other.size()) {
      throw std::invalid_argument("TMathVector::operator-: vector sizes do not match");
    }
    TMathVector result(size());
    for (size_t i = 0; i < size(); ++i) {
      result[i] = (*this)[i] - other[i];
    }
    return result;
  }

  TMathVector operator+(const T& scalar) const {
    TMathVector result(size());
    for (size_t i = 0; i < size(); ++i) {
      result[i] = (*this)[i] + scalar;
    }
    return result;
  }

  TMathVector operator-(const T& scalar) const {
    TMathVector result(size());
    for (size_t i = 0; i < size(); ++i) {
      result[i] = (*this)[i] - scalar;
    }
    return result;
  }

  TMathVector operator*(const T& scalar) const {
    TMathVector result(size());
    for (size_t i = 0; i < size(); ++i) {
      result[i] = (*this)[i] * scalar;
    }
    return result;
  }

  T operator*(const TMathVector& other) const {
    if (size() != other.size()) {
      throw std::invalid_argument("TMathVector::operator*: vector sizes do not match for dot product");
    }
    T dot = T();
    for (size_t i = 0; i < size(); ++i) {
      dot += (*this)[i] * other[i];
    }
    return dot;
  }
};
