#pragma once

#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <stdexcept>
#include <utility>
#include "DataStructure/TMathVector.h"

template <typename T>
class TTriangleMatrix {
 private:
  size_t size_;
  TVector<TMathVector<T>> rows_;

  void check_bounds(size_t row, size_t col) const {
    if (row >= size_ || col >= size_) {
      throw std::out_of_range("TTriangleMatrix: index out of range");
    }
  }

 public:
  explicit TTriangleMatrix(size_t n = 0) : size_(n), rows_(n) {
    for (size_t i = 0; i < n; ++i) {
      rows_[i] = TMathVector<T>(n - i);
    }
  }

  TTriangleMatrix(std::initializer_list<std::initializer_list<T>> init)
      : size_(init.size()), rows_(init.size()) {
    size_t i = 0;
    for (const auto& row_list : init) {
      if (row_list.size() != size_) {
        throw std::invalid_argument("TTriangleMatrix: initializer must be square");
      }
      rows_[i] = TMathVector<T>(size_ - i);
      size_t j = 0;
      for (const auto& val : row_list) {
        if (j >= i) {
          rows_[i][j - i] = val;
        }
        ++j;
      }
      ++i;
    }
  }

  TTriangleMatrix(const TTriangleMatrix& other) = default;
  TTriangleMatrix(TTriangleMatrix&& other) noexcept = default;
  TTriangleMatrix& operator=(const TTriangleMatrix& other) = default;
  TTriangleMatrix& operator=(TTriangleMatrix&& other) noexcept = default;

  size_t size() const noexcept { return size_; }

  T get(size_t row, size_t col) const {
    check_bounds(row, col);
    if (col < row) {
      return T();
    }
    return rows_[row][col - row];
  }

  void set(size_t row, size_t col, const T& value) {
    check_bounds(row, col);
    if (col < row) {
      throw std::out_of_range("TTriangleMatrix::set: cannot modify element below main diagonal");
    }
    rows_[row][col - row] = value;
  }

  class ConstRowAccessor {
   private:
    const TTriangleMatrix& matrix_;
    size_t row_;

   public:
    ConstRowAccessor(const TTriangleMatrix& matrix, size_t row)
        : matrix_(matrix), row_(row) {
      if (row_ >= matrix_.size_) {
        throw std::out_of_range("TTriangleMatrix: row index out of range");
      }
    }

    T operator[](size_t col) const {
      return matrix_.get(row_, col);
    }
  };

  class RowAccessor {
   private:
    TTriangleMatrix& matrix_;
    size_t row_;

   public:
    class ElementRef {
     private:
      TTriangleMatrix& matrix_;
      size_t row_;
      size_t col_;

     public:
      ElementRef(TTriangleMatrix& matrix, size_t row, size_t col) noexcept
          : matrix_(matrix), row_(row), col_(col) {}

      operator T() const {
        return matrix_.get(row_, col_);
      }

      ElementRef& operator=(const T& value) {
        matrix_.set(row_, col_, value);
        return *this;
      }

      ElementRef& operator=(const ElementRef& other) {
        matrix_.set(row_, col_, static_cast<T>(other));
        return *this;
      }
    };

    RowAccessor(TTriangleMatrix& matrix, size_t row)
        : matrix_(matrix), row_(row) {
      if (row_ >= matrix_.size_) {
        throw std::out_of_range("TTriangleMatrix: row index out of range");
      }
    }

    ElementRef operator[](size_t col) {
      matrix_.check_bounds(row_, col);
      return ElementRef(matrix_, row_, col);
    }

    T operator[](size_t col) const {
      return matrix_.get(row_, col);
    }
  };

  RowAccessor operator[](size_t row) {
    return RowAccessor(*this, row);
  }

  ConstRowAccessor operator[](size_t row) const {
    return ConstRowAccessor(*this, row);
  }

  bool operator==(const TTriangleMatrix& other) const {
    if (size_ != other.size_) {
      return false;
    }
    for (size_t i = 0; i < size_; ++i) {
      if (rows_[i] != other.rows_[i]) {
        return false;
      }
    }
    return true;
  }

  bool operator!=(const TTriangleMatrix& other) const {
    return !(*this == other);
  }

  TTriangleMatrix operator+(const TTriangleMatrix& other) const {
    if (size_ != other.size_) {
      throw std::invalid_argument("TTriangleMatrix::operator+: matrix sizes do not match");
    }
    TTriangleMatrix result(size_);
    for (size_t i = 0; i < size_; ++i) {
      result.rows_[i] = rows_[i] + other.rows_[i];
    }
    return result;
  }

  TTriangleMatrix operator-(const TTriangleMatrix& other) const {
    if (size_ != other.size_) {
      throw std::invalid_argument("TTriangleMatrix::operator-: matrix sizes do not match");
    }
    TTriangleMatrix result(size_);
    for (size_t i = 0; i < size_; ++i) {
      result.rows_[i] = rows_[i] - other.rows_[i];
    }
    return result;
  }

  friend std::ostream& operator<<(std::ostream& os, const TTriangleMatrix& m) {
    for (size_t i = 0; i < m.size_; ++i) {
      os << "[ ";
      for (size_t j = 0; j < m.size_; ++j) {
        os << m.get(i, j);
        if (j + 1 < m.size_) {
          os << ' ';
        }
      }
      os << " ]\n";
    }
    return os;
  }
};
