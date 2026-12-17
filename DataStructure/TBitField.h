#pragma once

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>

class TBitField {
 public:
  using BlockType = uint32_t;

 private:
  static constexpr size_t kBitsPerBlock = sizeof(BlockType) * 8;

  size_t bit_len_;
  size_t block_count_;
  BlockType* blocks_;

  static size_t calc_block_count(size_t bit_len) noexcept {
    return (bit_len + kBitsPerBlock - 1) / kBitsPerBlock;
  }

  void check_bit_index(size_t index) const {
    if (index >= bit_len_) {
      throw std::out_of_range("TBitField: bit index out of range");
    }
  }

  void mask_unused_bits() noexcept {
    const size_t remainder = bit_len_ % kBitsPerBlock;
    if (remainder != 0 && block_count_ > 0) {
      const BlockType mask = (BlockType{1} << remainder) - BlockType{1};
      blocks_[block_count_ - 1] &= mask;
    }
  }

 public:
  explicit TBitField(size_t bit_len = 0)
      : bit_len_(bit_len),
        block_count_(calc_block_count(bit_len)),
        blocks_(block_count_ > 0 ? new BlockType[block_count_]() : nullptr) {}

  TBitField(const TBitField& other)
      : bit_len_(other.bit_len_),
        block_count_(other.block_count_),
        blocks_(other.block_count_ > 0 ? new BlockType[other.block_count_]() : nullptr) {
    for (size_t i = 0; i < block_count_; ++i) {
      blocks_[i] = other.blocks_[i];
    }
  }

  TBitField(TBitField&& other) noexcept
      : bit_len_(other.bit_len_),
        block_count_(other.block_count_),
        blocks_(other.blocks_) {
    other.bit_len_ = 0;
    other.block_count_ = 0;
    other.blocks_ = nullptr;
  }

  ~TBitField() {
    delete[] blocks_;
  }

  TBitField& operator=(const TBitField& other) {
    if (this != &other) {
      BlockType* new_blocks =
          other.block_count_ > 0 ? new BlockType[other.block_count_]() : nullptr;
      for (size_t i = 0; i < other.block_count_; ++i) {
        new_blocks[i] = other.blocks_[i];
      }
      delete[] blocks_;
      blocks_ = new_blocks;
      bit_len_ = other.bit_len_;
      block_count_ = other.block_count_;
    }
    return *this;
  }

  TBitField& operator=(TBitField&& other) noexcept {
    if (this != &other) {
      delete[] blocks_;
      blocks_ = other.blocks_;
      bit_len_ = other.bit_len_;
      block_count_ = other.block_count_;
      other.blocks_ = nullptr;
      other.bit_len_ = 0;
      other.block_count_ = 0;
    }
    return *this;
  }

  size_t size() const noexcept { return bit_len_; }

  bool get_bit(size_t index) const {
    check_bit_index(index);
    const size_t block_idx = index / kBitsPerBlock;
    const size_t bit_offset = index % kBitsPerBlock;
    return ((blocks_[block_idx] >> bit_offset) & BlockType{1}) != 0;
  }

  void set_bit(size_t index) {
    check_bit_index(index);
    const size_t block_idx = index / kBitsPerBlock;
    const size_t bit_offset = index % kBitsPerBlock;
    blocks_[block_idx] |= (BlockType{1} << bit_offset);
  }

  void clear_bit(size_t index) {
    check_bit_index(index);
    const size_t block_idx = index / kBitsPerBlock;
    const size_t bit_offset = index % kBitsPerBlock;
    blocks_[block_idx] &= ~(BlockType{1} << bit_offset);
  }

  void flip_bit(size_t index) {
    check_bit_index(index);
    const size_t block_idx = index / kBitsPerBlock;
    const size_t bit_offset = index % kBitsPerBlock;
    blocks_[block_idx] ^= (BlockType{1} << bit_offset);
  }

  bool operator==(const TBitField& other) const noexcept {
    if (bit_len_ != other.bit_len_) {
      return false;
    }
    for (size_t i = 0; i < block_count_; ++i) {
      if (blocks_[i] != other.blocks_[i]) {
        return false;
      }
    }
    return true;
  }

  bool operator!=(const TBitField& other) const noexcept {
    return !(*this == other);
  }

  TBitField operator~() const {
    TBitField result(bit_len_);
    for (size_t i = 0; i < block_count_; ++i) {
      result.blocks_[i] = ~blocks_[i];
    }
    result.mask_unused_bits();
    return result;
  }

  TBitField operator|(const TBitField& other) const {
    if (bit_len_ != other.bit_len_) {
      throw std::invalid_argument("TBitField::operator|: bitfield sizes do not match");
    }
    TBitField result(bit_len_);
    for (size_t i = 0; i < block_count_; ++i) {
      result.blocks_[i] = blocks_[i] | other.blocks_[i];
    }
    return result;
  }

  TBitField operator&(const TBitField& other) const {
    if (bit_len_ != other.bit_len_) {
      throw std::invalid_argument("TBitField::operator&: bitfield sizes do not match");
    }
    TBitField result(bit_len_);
    for (size_t i = 0; i < block_count_; ++i) {
      result.blocks_[i] = blocks_[i] & other.blocks_[i];
    }
    return result;
  }

  TBitField operator^(const TBitField& other) const {
    if (bit_len_ != other.bit_len_) {
      throw std::invalid_argument("TBitField::operator^: bitfield sizes do not match");
    }
    TBitField result(bit_len_);
    for (size_t i = 0; i < block_count_; ++i) {
      result.blocks_[i] = blocks_[i] ^ other.blocks_[i];
    }
    return result;
  }
};
