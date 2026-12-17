#include <gtest/gtest.h>
#include "DataStructure/TMathVector.h"

TEST(TMathVectorTest, EqualityAndInequality) {
  TMathVector<int> a(3);
  a[0] = 1;
  a[1] = 2;
  a[2] = 3;

  TMathVector<int> b(a);
  TMathVector<int> c(3);
  c[0] = 1;
  c[1] = 2;
  c[2] = 4;

  EXPECT_TRUE(a == b);
  EXPECT_FALSE(a != b);
  EXPECT_TRUE(a != c);
  EXPECT_FALSE(a == c);
}

TEST(TMathVectorTest, VectorAdditionAndSubtraction) {
  TMathVector<int> a(3);
  a[0] = 10;
  a[1] = 20;
  a[2] = 30;

  TMathVector<int> b(3);
  b[0] = 1;
  b[1] = 5;
  b[2] = 10;

  TMathVector<int> sum = a + b;
  EXPECT_EQ(sum[0], 11);
  EXPECT_EQ(sum[1], 25);
  EXPECT_EQ(sum[2], 40);

  TMathVector<int> diff = a - b;
  EXPECT_EQ(diff[0], 9);
  EXPECT_EQ(diff[1], 15);
  EXPECT_EQ(diff[2], 20);
}

TEST(TMathVectorTest, ScalarOpsAndDotProduct) {
  TMathVector<int> v(3);
  v[0] = 1;
  v[1] = 2;
  v[2] = 3;

  TMathVector<int> scaled = v * 3;
  EXPECT_EQ(scaled[0], 3);
  EXPECT_EQ(scaled[1], 6);
  EXPECT_EQ(scaled[2], 9);

  TMathVector<int> plus_s = v + 10;
  EXPECT_EQ(plus_s[0], 11);
  EXPECT_EQ(plus_s[2], 13);

  TMathVector<int> minus_s = plus_s - 10;
  EXPECT_TRUE(minus_s == v);

  int dot = v * scaled;
  EXPECT_EQ(dot, 1 * 3 + 2 * 6 + 3 * 9);
}

TEST(TMathVectorTest, SizeMismatchThrows) {
  TMathVector<int> a(2);
  TMathVector<int> b(3);

  EXPECT_THROW((void)(a + b), std::invalid_argument);
  EXPECT_THROW((void)(a - b), std::invalid_argument);
  EXPECT_THROW((void)(a * b), std::invalid_argument);
}
