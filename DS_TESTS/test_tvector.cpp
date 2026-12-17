#include <gtest/gtest.h>
#include "DataStructure/TVector.h"

TEST(TVectorTest, DefaultAndSizedConstructor) {
  TVector<int> empty_vec;
  EXPECT_EQ(empty_vec.size(), 0u);
  EXPECT_EQ(empty_vec.capacity(), 0u);
  EXPECT_TRUE(empty_vec.empty());

  TVector<int> sized_vec(4);
  EXPECT_EQ(sized_vec.size(), 4u);
  EXPECT_GE(sized_vec.capacity(), 4u);
  EXPECT_FALSE(sized_vec.empty());
  for (size_t i = 0; i < sized_vec.size(); ++i) {
    EXPECT_EQ(sized_vec[i], 0);
  }
}

TEST(TVectorTest, IndexingAndAtThrowsOutOfRange) {
  TVector<int> vec(3);
  vec[0] = 10;
  vec[1] = 20;
  vec[2] = 30;

  EXPECT_EQ(vec.at(0), 10);
  EXPECT_EQ(vec.at(1), 20);
  EXPECT_EQ(vec.at(2), 30);
  EXPECT_THROW(vec.at(3), std::out_of_range);
}

TEST(TVectorTest, ReserveResizeAndShrinkToFit) {
  TVector<int> vec(2);
  vec[0] = 5;
  vec[1] = 8;

  vec.reserve(10);
  EXPECT_EQ(vec.size(), 2u);
  EXPECT_GE(vec.capacity(), 10u);
  EXPECT_EQ(vec[0], 5);
  EXPECT_EQ(vec[1], 8);

  vec.shrink_to_fit();
  EXPECT_EQ(vec.size(), 2u);
  EXPECT_EQ(vec.capacity(), 2u);

  vec.resize(4);
  EXPECT_EQ(vec.size(), 4u);
  EXPECT_EQ(vec[0], 5);
  EXPECT_EQ(vec[1], 8);
  EXPECT_EQ(vec[2], 0);
  EXPECT_EQ(vec[3], 0);
}

TEST(TVectorTest, CopyAndMoveSemantics) {
  TVector<int> original(3);
  original[0] = 1;
  original[1] = 2;
  original[2] = 3;

  TVector<int> copied(original);
  EXPECT_EQ(copied.size(), 3u);
  EXPECT_EQ(copied[1], 2);

  copied[1] = 99;
  EXPECT_EQ(original[1], 2);

  TVector<int> moved(std::move(copied));
  EXPECT_EQ(moved.size(), 3u);
  EXPECT_EQ(moved[1], 99);
}
