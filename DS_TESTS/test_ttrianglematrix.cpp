#include <sstream>
#include <gtest/gtest.h>
#include "DataStructure/TTriangleMatrix.h"

TEST(TTriangleMatrixTest, InitializerListIndexingAndOutput) {
  TTriangleMatrix<int> a({
      {3, 4, 3, 0, 0},
      {0, 4, 3, 5, 1},
      {0, 0, 3, 5, 1},
      {0, 0, 0, 5, 1},
      {0, 0, 0, 0, 1},
  });

  EXPECT_EQ(a.size(), 5u);
  EXPECT_EQ(static_cast<int>(a[4][1]), 0);

  a[2][3] = -6;
  EXPECT_EQ(static_cast<int>(a[2][3]), -6);

  EXPECT_THROW((a[4][1] = 5), std::out_of_range);

  std::ostringstream oss;
  oss << a;
  EXPECT_NE(oss.str().find("[ 3 4 3 0 0 ]"), std::string::npos);
  EXPECT_NE(oss.str().find("[ 0 0 3 -6 1 ]"), std::string::npos);
}

TEST(TTriangleMatrixTest, EqualityAddAndSubtract) {
  TTriangleMatrix<int> a(2);
  a[0][0] = 4;
  a[0][1] = 6;
  a[1][1] = 8;

  TTriangleMatrix<int> b(2);
  b[0][0] = 1;
  b[0][1] = 2;
  b[1][1] = 3;

  TTriangleMatrix<int> a_copy(a);
  EXPECT_TRUE(a == a_copy);
  EXPECT_FALSE(a != a_copy);
  EXPECT_TRUE(a != b);

  TTriangleMatrix<int> sum = a + b;
  EXPECT_EQ(static_cast<int>(sum[0][0]), 5);
  EXPECT_EQ(static_cast<int>(sum[0][1]), 8);
  EXPECT_EQ(static_cast<int>(sum[1][1]), 11);
  EXPECT_EQ(static_cast<int>(sum[1][0]), 0);

  TTriangleMatrix<int> diff = a - b;
  EXPECT_EQ(static_cast<int>(diff[0][0]), 3);
  EXPECT_EQ(static_cast<int>(diff[0][1]), 4);
  EXPECT_EQ(static_cast<int>(diff[1][1]), 5);
  EXPECT_EQ(static_cast<int>(diff[1][0]), 0);
}
