// Copyright 2026 ADS student project

#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

#include "lib_multistack/multistack.h"

TEST(MultiStackTest, DividesInitialMemory) {
  MultiStack<int> stacks(3, 14);
  EXPECT_EQ(stacks.capacity(0), 5u);
  EXPECT_EQ(stacks.capacity(1), 5u);
  EXPECT_EQ(stacks.capacity(2), 4u);
  for (std::size_t i = 0; i < 3; ++i) {
    EXPECT_TRUE(stacks.empty(i));
    EXPECT_EQ(stacks.size(i), 0u);
  }
}

TEST(MultiStackTest, MatchesTeacherRepackExample) {
  MultiStack<int> stacks(3, 14);
  stacks.push(0, 3);
  stacks.push(0, 7);
  stacks.push(2, 4);
  stacks.push(2, 9);
  stacks.push(2, 8);
  stacks.push(2, 4);
  stacks.pop(0);
  stacks.push(0, 4);
  stacks.push(2, 5);
  EXPECT_EQ(stacks.capacity(0), 4u);
  EXPECT_EQ(stacks.capacity(1), 1u);
  EXPECT_EQ(stacks.capacity(2), 9u);
  EXPECT_EQ(stacks.top(0), 4);
  stacks.pop(0);
  EXPECT_EQ(stacks.top(0), 3);
  for (int value : {5, 4, 8, 9, 4}) {
    EXPECT_EQ(stacks.top(2), value);
    stacks.pop(2);
  }
  EXPECT_TRUE(stacks.empty(2));
  stacks.push(1, 42);
  EXPECT_EQ(stacks.top(1), 42);
}

TEST(MultiStackTest, RejectsInvalidArgumentsAndEmptyAccess) {
  EXPECT_THROW((MultiStack<int>(0, 10)), std::invalid_argument);
  EXPECT_THROW((MultiStack<int>(3, 2)), std::invalid_argument);
  MultiStack<int> stacks(3, 3);
  EXPECT_THROW(stacks.push(3, 1), std::out_of_range);
  EXPECT_THROW(stacks.top(3), std::out_of_range);
  EXPECT_THROW(stacks.pop(3), std::out_of_range);
  EXPECT_THROW(stacks.size(3), std::out_of_range);
  EXPECT_THROW(stacks.capacity(3), std::out_of_range);
  EXPECT_THROW(stacks.top(0), std::out_of_range);
  EXPECT_THROW(stacks.pop(0), std::out_of_range);
}

TEST(MultiStackTest, UsesAllSharedMemoryAndReusesFreedCell) {
  MultiStack<int> stacks(3, 7);
  for (int i = 0; i < 7; ++i) {
    stacks.push(0, i);
  }
  EXPECT_THROW(stacks.push(1, 99), std::overflow_error);
  EXPECT_EQ(stacks.top(0), 6);
  stacks.pop(0);
  stacks.push(1, 99);
  EXPECT_EQ(stacks.top(1), 99);
  EXPECT_EQ(stacks.top(0), 5);
  EXPECT_EQ(stacks.size(0), 6u);
}

TEST(MultiStackTest, CopiesAreIndependent) {
  MultiStack<int> stacks(2, 4);
  stacks.push(0, 10);
  MultiStack<int> duplicate(stacks);
  duplicate.push(0, 20);
  MultiStack<int> assigned(1, 1);
  assigned = duplicate;
  duplicate.pop(0);
  EXPECT_EQ(stacks.top(0), 10);
  EXPECT_EQ(duplicate.top(0), 10);
  EXPECT_EQ(assigned.top(0), 20);
}

TEST(MultiStackTest, RepackAcceptsReferenceToExistingElement) {
  MultiStack<int> stacks(2, 4);
  stacks.push(0, 10);
  stacks.push(0, 20);
  stacks.push(0, stacks.top(0));
  EXPECT_EQ(stacks.top(0), 20);
  EXPECT_EQ(stacks.size(0), 3u);
}

TEST(MultiStackTest, RepeatedRepackingPreservesEveryStack) {
  MultiStack<int> stacks(4, 19);
  std::vector<std::vector<int>> expected(4);
  std::size_t used = 0;
  unsigned int state = 17;
  for (int step = 0; step < 1000; ++step) {
    state = state * 1664525u + 1013904223u;
    std::size_t index = (state >> 16) % 4;
    if (!expected[index].empty() && (used == 19 || state % 3 == 0)) {
      EXPECT_EQ(stacks.top(index), expected[index].back());
      stacks.pop(index);
      expected[index].pop_back();
      --used;
    } else if (used < 19) {
      stacks.push(index, step);
      expected[index].push_back(step);
      ++used;
    }
    std::size_t capacity = 0;
    for (std::size_t i = 0; i < 4; ++i) {
      EXPECT_EQ(stacks.size(i), expected[i].size());
      capacity += stacks.capacity(i);
      if (!expected[i].empty()) {
        EXPECT_EQ(stacks.top(i), expected[i].back());
      }
    }
    EXPECT_EQ(capacity, 19u);
  }
  for (std::size_t i = 0; i < 4; ++i) {
    while (!expected[i].empty()) {
      EXPECT_EQ(stacks.top(i), expected[i].back());
      stacks.pop(i);
      expected[i].pop_back();
    }
  }
}
