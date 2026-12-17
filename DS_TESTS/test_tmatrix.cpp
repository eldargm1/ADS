#include <gtest/gtest.h>
#include "DataStructure/TMatrix.h"

TEST(TMatrixTest, ConstructionIndexingAndEquality) {
  TMatrix<int> m1(2);
  m1[0][0] = 1;
  m1[0][1] = 2;
  m1[1][0] = 3;
  m1[1][1] = 4;

  TMatrix<int> m2(m1);
  EXPECT_EQ(m1.size(), 2u);
  EXPECT_TRUE(m1 == m2);
  EXPECT_FALSE(m1 != m2);

  m2[1][1] = 9;
  EXPECT_TRUE(m1 != m2);
}

TEST(TMatrixTest, AdditionAndSubtraction) {
  TMatrix<int> a(2);
  a[0][0] = 5;
  a[0][1] = 7;
  a[1][0] = 2;
  a[1][1] = 4;

  TMatrix<int> b(2);
  b[0][0] = 1;
  b[0][1] = 2;
  b[1][0] = 2;
  b[1][1] = 1;

  TMatrix<int> sum = a + b;
  EXPECT_EQ(sum[0][0], 6);
  EXPECT_EQ(sum[0][1], 9);
  EXPECT_EQ(sum[1][0], 4);
  EXPECT_EQ(sum[1][1], 5);

  TMatrix<int> diff = a - b;
  EXPECT_EQ(diff[0][0], 4);
  EXPECT_EQ(diff[0][1], 5);
  EXPECT_EQ(diff[1][0], 0);
  EXPECT_EQ(diff[1][1], 3);
}

TEST(TMatrixTest, MatrixMultiplication) {
  TMatrix<int> a(2);
  a[0][0] = 1;
  a[0][1] = 2;
  a[1][0] = 3;
  a[1][1] = 4;

  TMatrix<int> b(2);
  b[0][0] = 2;
  b[0][1] = 0;
  b[1][0] = 1;
  b[1][1] = 2;

  TMatrix<int> prod = a * b;
  EXPECT_EQ(prod[0][0], 4);
  EXPECT_EQ(prod[0][1], 4);
  EXPECT_EQ(prod[1][0], 10);
  EXPECT_EQ(prod[1][1], 8);
}

TEST(TMatrixTest, SizeMismatchThrows) {
  TMatrix<int> a(2);
  TMatrix<int> b(3);

  EXPECT_THROW((void)(a + b), std::invalid_argument);
  EXPECT_THROW((void)(a - b), std::invalid_argument);
  EXPECT_THROW((void)(a * b), std::invalid_argument);
}
