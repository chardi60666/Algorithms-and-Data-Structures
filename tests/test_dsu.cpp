// Copyright 2026 ADS student project
#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>
#include <vector>

#include "lib_dsu/dsu.h"

TEST(DSUTest, StartsWithSeparateSets) {
  DSU dsu(9);
  for (std::size_t i = 1; i <= 9; ++i) {
    EXPECT_EQ(dsu.find(i), i);
  }
}

TEST(DSUTest, MatchesAssignmentExample) {
  DSU dsu(9);
  dsu.unite(1, 5);
  dsu.unite(3, 6);
  dsu.unite(2, 6);
  dsu.unite(5, 2);
  for (std::size_t i : {1u, 2u, 3u, 5u, 6u}) {
    EXPECT_EQ(dsu.find(i), 6u);
  }
  EXPECT_EQ(dsu.find(4), 4u);
  EXPECT_EQ(dsu.find(7), 7u);
  EXPECT_EQ(dsu.find(8), 8u);
  EXPECT_EQ(dsu.find(9), 9u);
}

TEST(DSUTest, JoinsLowerRankToHigherRankInEitherOrder) {
  DSU dsu(6);
  dsu.unite(1, 2);
  dsu.unite(2, 3);
  dsu.unite(4, 2);
  EXPECT_EQ(dsu.find(1), 2u);
  EXPECT_EQ(dsu.find(3), 2u);
  EXPECT_EQ(dsu.find(4), 2u);
  EXPECT_EQ(dsu.find(5), 5u);
}

TEST(DSUTest, RepeatedAndSelfUnionsPreserveRepresentative) {
  DSU dsu(3);
  dsu.unite(1, 1);
  EXPECT_EQ(dsu.find(1), 1u);
  dsu.unite(1, 2);
  const auto root = dsu.find(1);
  dsu.unite(2, 1);
  dsu.unite(1, 2);
  EXPECT_EQ(dsu.find(1), root);
  EXPECT_EQ(dsu.find(2), root);
}

TEST(DSUTest, EmptyAndSingleElementSets) {
  DSU empty(0);
  EXPECT_THROW(empty.find(0), std::out_of_range);
  EXPECT_THROW(empty.find(1), std::out_of_range);
  EXPECT_THROW(empty.unite(1, 1), std::out_of_range);
  DSU single(1);
  single.unite(1, 1);
  EXPECT_EQ(single.find(1), 1u);
}

TEST(DSUTest, RejectsInvalidElementsWithoutMergingSets) {
  DSU dsu(3);
  for (std::size_t invalid : {std::size_t{0}, std::size_t{4},
                            std::numeric_limits<std::size_t>::max()}) {
    EXPECT_THROW(dsu.find(invalid), std::out_of_range);
    EXPECT_THROW(dsu.unite(invalid, 1), std::out_of_range);
    EXPECT_THROW(dsu.unite(1, invalid), std::out_of_range);
  }
  EXPECT_EQ(dsu.find(1), 1u);
  EXPECT_EQ(dsu.find(2), 2u);
}

TEST(DSUTest, FindsRootsThroughMultipleLevelsRepeatedly) {
  DSU dsu(64);
  for (std::size_t step = 1; step < 64; step *= 2) {
    for (std::size_t i = 1; i <= 64; i += step * 2) {
      dsu.unite(i, i + step);
    }
  }
  for (int repeat = 0; repeat < 3; ++repeat) {
    for (std::size_t i = 1; i <= 64; ++i) {
      EXPECT_EQ(dsu.find(i), 64u);
    }
  }
}

TEST(DSUTest, MatchesIndependentSetLabels) {
  DSU dsu(31);
  std::vector<std::size_t> labels(31);
  for (std::size_t i = 0; i < labels.size(); ++i) labels[i] = i;
  for (std::size_t step = 0; step < 150; ++step) {
    const std::size_t a = (step * 7 + 3) % 31;
    const std::size_t b = (step * 13 + 1) % 31;
    const auto old_label = labels[a];
    const auto new_label = labels[b];
    dsu.unite(a + 1, b + 1);
    for (auto& label : labels) {
      if (label == old_label) label = new_label;
    }
    for (std::size_t i = 0; i < 31; ++i) {
      for (std::size_t j = 0; j < 31; ++j) {
        EXPECT_EQ(dsu.find(i + 1) == dsu.find(j + 1), labels[i] == labels[j]);
      }
    }
  }
}
