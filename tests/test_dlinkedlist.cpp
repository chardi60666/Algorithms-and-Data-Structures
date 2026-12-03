// Copyright 2026 ADS student project

#include <gtest/gtest.h>

#include <stdexcept>
#include <utility>

#include "lib_dlinkedlist/dlinkedlist.h"

TEST(DLinkedListTest, LinksBothEndsAndReusesEmptyList) {
  DLinkedList<int> list;
  EXPECT_THROW(list.pop_back(), std::out_of_range);
  list.push_front(2);
  list.push_front(1);
  list.push_back(3);
  EXPECT_EQ(list.size(), 3u);
  list.pop_front();
  EXPECT_EQ(list.front(), 2);
  list.pop_back();
  EXPECT_EQ(list.back(), 2);
  list.pop_back();
  EXPECT_TRUE(list.empty());
  list.push_back(4);
  EXPECT_EQ(list.front(), 4);
  list.clear();
  EXPECT_EQ(list.begin(), list.end());
}

TEST(DLinkedListTest, IteratorSupportsEveryRequestedOperator) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);
  auto it = list.begin();
  *it = 10;
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(*(it++), 10);
  EXPECT_EQ(*(++it), 3);
  EXPECT_EQ(*(it--), 3);
  EXPECT_EQ(*(--it), 10);
  it += 3;
  EXPECT_EQ(it, list.end());
  it -= 2;
  EXPECT_EQ(*it, 2);
  auto assigned = list.end();
  assigned = it;
  EXPECT_EQ(assigned, it);
  EXPECT_NE(it, list.end());
  EXPECT_EQ(*(list.begin() + 2), 3);
  EXPECT_EQ(*(list.end() - 3), 10);
  EXPECT_THROW(--list.begin(), std::out_of_range);
  EXPECT_THROW(++list.end(), std::out_of_range);
  EXPECT_THROW(*list.end(), std::out_of_range);
}

TEST(DLinkedListTest, CopiesAndMovesOwnTheirNodes) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  DLinkedList<int> duplicate(list);
  duplicate.pop_front();
  EXPECT_EQ(list.front(), 1);
  DLinkedList<int> assigned;
  assigned = list;
  assigned.pop_back();
  EXPECT_EQ(list.back(), 2);
  DLinkedList<int> moved(std::move(duplicate));
  EXPECT_TRUE(duplicate.empty());
  EXPECT_EQ(moved.front(), 2);
  assigned = std::move(moved);
  EXPECT_TRUE(moved.empty());
  EXPECT_EQ(assigned.back(), 2);
}
