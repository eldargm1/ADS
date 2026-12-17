#include <gtest/gtest.h>
#include "DataStructure/TBitField.h"

TEST(TBitFieldTest, SetClearFlipAndBounds) {
  TBitField bf(70);
  EXPECT_EQ(bf.size(), 70u);

  for (size_t i = 0; i < bf.size(); ++i) {
    EXPECT_FALSE(bf.get_bit(i));
  }

  bf.set_bit(0);
  bf.set_bit(31);
  bf.set_bit(32);
  bf.set_bit(69);

  EXPECT_TRUE(bf.get_bit(0));
  EXPECT_TRUE(bf.get_bit(31));
  EXPECT_TRUE(bf.get_bit(32));
  EXPECT_TRUE(bf.get_bit(69));
  EXPECT_FALSE(bf.get_bit(1));

  bf.clear_bit(32);
  EXPECT_FALSE(bf.get_bit(32));

  bf.flip_bit(1);
  bf.flip_bit(69);
  EXPECT_TRUE(bf.get_bit(1));
  EXPECT_FALSE(bf.get_bit(69));

  EXPECT_THROW((void)bf.get_bit(70), std::out_of_range);
  EXPECT_THROW(bf.set_bit(70), std::out_of_range);
  EXPECT_THROW(bf.clear_bit(70), std::out_of_range);
  EXPECT_THROW(bf.flip_bit(70), std::out_of_range);
}

TEST(TBitFieldTest, BitwiseOpsAndEquality) {
  TBitField a(10);
  TBitField b(10);

  a.set_bit(1);
  a.set_bit(2);
  a.set_bit(9);

  b.set_bit(2);
  b.set_bit(5);
  b.set_bit(9);

  TBitField a_copy(a);
  EXPECT_TRUE(a == a_copy);
  EXPECT_FALSE(a != a_copy);
  EXPECT_TRUE(a != b);

  TBitField or_res = a | b;
  EXPECT_TRUE(or_res.get_bit(1));
  EXPECT_TRUE(or_res.get_bit(2));
  EXPECT_TRUE(or_res.get_bit(5));
  EXPECT_TRUE(or_res.get_bit(9));
  EXPECT_FALSE(or_res.get_bit(0));

  TBitField and_res = a & b;
  EXPECT_FALSE(and_res.get_bit(1));
  EXPECT_TRUE(and_res.get_bit(2));
  EXPECT_FALSE(and_res.get_bit(5));
  EXPECT_TRUE(and_res.get_bit(9));

  TBitField xor_res = a ^ b;
  EXPECT_TRUE(xor_res.get_bit(1));
  EXPECT_FALSE(xor_res.get_bit(2));
  EXPECT_TRUE(xor_res.get_bit(5));
  EXPECT_FALSE(xor_res.get_bit(9));

  TBitField inv = ~a;
  EXPECT_FALSE(inv.get_bit(1));
  EXPECT_TRUE(inv.get_bit(0));
  EXPECT_TRUE(inv.get_bit(8));
  EXPECT_THROW((void)inv.get_bit(10), std::out_of_range);

  TBitField diff_size(8);
  EXPECT_THROW((void)(a | diff_size), std::invalid_argument);
  EXPECT_THROW((void)(a & diff_size), std::invalid_argument);
  EXPECT_THROW((void)(a ^ diff_size), std::invalid_argument);
}
