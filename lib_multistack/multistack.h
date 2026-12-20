#ifndef LIB_MULTISTACK_MULTISTACK_H_
#define LIB_MULTISTACK_MULTISTACK_H_

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class MultiStack {
 public:
  MultiStack(size_t stack_count, size_t total_size)
      : stack_count_(stack_count),
        total_size_(total_size),
        data_(total_size),
        left_(stack_count, 0),
        right_(stack_count, 0),
        top_(stack_count, 0),
        counts_(stack_count, 0) {
    if (stack_count_ == 0 || total_size_ == 0 || stack_count_ > total_size_) {
      throw std::invalid_argument("Invalid MultiStack dimensions");
    }

    const size_t base = total_size_ / stack_count_;
    const size_t rem = total_size_ % stack_count_;
    size_t cursor = 0;

    for (size_t i = 0; i < stack_count_; ++i) {
      const size_t cap = base + (i < rem ? 1 : 0);
      left_[i] = cursor;
      right_[i] = cursor + cap;
      top_[i] = cursor;
      cursor += cap;
    }
  }

  size_t stack_count() const noexcept { return stack_count_; }
  size_t total_size() const noexcept { return total_size_; }

  size_t total_used() const noexcept {
    size_t sum = 0;
    for (size_t c : counts_) {
      sum += c;
    }
    return sum;
  }

  bool empty(size_t stack_idx) const {
    validate_index(stack_idx);
    return counts_[stack_idx] == 0;
  }

  bool is_empty(size_t stack_idx) const { return empty(stack_idx); }

  size_t size(size_t stack_idx) const {
    validate_index(stack_idx);
    return counts_[stack_idx];
  }

  bool full() const noexcept { return total_used() == total_size_; }
  bool is_full() const noexcept { return full(); }

  void push(size_t stack_idx, const T& value) {
    validate_index(stack_idx);

    if (top_[stack_idx] == right_[stack_idx]) {
      if (full()) {
        throw std::overflow_error("MultiStack is full");
      }
      repack();
    }

    data_[top_[stack_idx]] = value;
    ++top_[stack_idx];
    ++counts_[stack_idx];
  }

  void push(size_t stack_idx, T&& value) {
    validate_index(stack_idx);

    if (top_[stack_idx] == right_[stack_idx]) {
      if (full()) {
        throw std::overflow_error("MultiStack is full");
      }
      repack();
    }

    data_[top_[stack_idx]] = std::move(value);
    ++top_[stack_idx];
    ++counts_[stack_idx];
  }

  T pop(size_t stack_idx) {
    validate_index(stack_idx);
    if (counts_[stack_idx] == 0) {
      throw std::underflow_error("MultiStack is empty");
    }

    --top_[stack_idx];
    --counts_[stack_idx];
    return std::move(data_[top_[stack_idx]]);
  }

  T& top(size_t stack_idx) {
    validate_index(stack_idx);
    if (counts_[stack_idx] == 0) {
      throw std::logic_error("MultiStack is empty");
    }
    return data_[top_[stack_idx] - 1];
  }

  const T& top(size_t stack_idx) const {
    validate_index(stack_idx);
    if (counts_[stack_idx] == 0) {
      throw std::logic_error("MultiStack is empty");
    }
    return data_[top_[stack_idx] - 1];
  }

 private:
  size_t stack_count_;
  size_t total_size_;
  std::vector<T> data_;
  std::vector<size_t> left_;
  std::vector<size_t> right_;
  std::vector<size_t> top_;
  std::vector<size_t> counts_;

  void validate_index(size_t stack_idx) const {
    if (stack_idx >= stack_count_) {
      throw std::out_of_range("Stack index out of range");
    }
  }

  void repack() {
    const size_t used = total_used();
    const size_t free_space = total_size_ - used;
    const size_t base_free = free_space / stack_count_;
    const size_t rem_free = free_space % stack_count_;

    std::vector<T> compacted;
    compacted.reserve(used);
    for (size_t i = 0; i < stack_count_; ++i) {
      for (size_t k = 0; k < counts_[i]; ++k) {
        compacted.push_back(std::move(data_[left_[i] + k]));
      }
    }

    size_t src = 0;
    size_t cursor = 0;
    for (size_t i = 0; i < stack_count_; ++i) {
      const size_t new_cap = counts_[i] + base_free + (i < rem_free ? 1 : 0);
      left_[i] = cursor;
      right_[i] = cursor + new_cap;

      for (size_t k = 0; k < counts_[i]; ++k) {
        data_[cursor + k] = std::move(compacted[src + k]);
      }
      src += counts_[i];
      top_[i] = cursor + counts_[i];
      cursor += new_cap;
    }
  }
};

#endif  // LIB_MULTISTACK_MULTISTACK_H_
