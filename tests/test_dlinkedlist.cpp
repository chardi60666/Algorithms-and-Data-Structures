// Copyright 2026 ADS student project

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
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

TEST(DLinkedListTest, HandlesLargeSequenceAndReportsSize) {
  DLinkedList<int> list;
  for (int i = 0; i < 1000; ++i) {
    list.push_back(i);
  }
  for (int i = 0; i < 1000; ++i) {
    EXPECT_EQ(list.front(), i);
    EXPECT_EQ(list.back(), 999);
    EXPECT_EQ(list.size(), static_cast<std::size_t>(1000 - i));
    list.pop_front();
  }
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.begin(), list.end());
}

TEST(DLinkedListTest, PushFrontPreservesReverseOrder) {
  DLinkedList<int> list;
  for (int i = 0; i < 100; ++i) {
    list.push_front(i);
  }
  for (int i = 99; i >= 0; --i) {
    EXPECT_EQ(list.front(), i);
    EXPECT_EQ(list.back(), 0);
    list.pop_front();
  }
  list.push_front(42);
  EXPECT_EQ(list.back(), 42);
}

TEST(DLinkedListTest, EmptyCopiesAndAssignmentClearOldNodes) {
  DLinkedList<int> empty;
  DLinkedList<int> duplicate(empty);
  EXPECT_TRUE(duplicate.empty());
  duplicate.push_back(1);
  duplicate = empty;
  EXPECT_TRUE(duplicate.empty());
  duplicate.push_front(2);
  EXPECT_EQ(duplicate.back(), 2);
  duplicate.clear();
  duplicate.clear();
  EXPECT_EQ(duplicate.size(), 0u);
  EXPECT_THROW(duplicate.front(), std::out_of_range);
  EXPECT_THROW(duplicate.back(), std::out_of_range);
  EXPECT_THROW(duplicate.pop_front(), std::out_of_range);
}

TEST(DLinkedListTest, SelfAssignmentPreservesNodes) {
  DLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  auto* alias = &list;
  list = *alias;
  EXPECT_EQ(list.size(), 2u);
  list = std::move(*alias);
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 2);
}

TEST(DLinkedListTest, IteratorMutationAndAdditionDoNotChangeOriginalPosition) {
  DLinkedList<std::string> list;
  list.push_back("one");
  list.push_back("two");
  auto first = list.begin();
  auto second = first + 1;
  EXPECT_EQ(*first, "one");
  *second = "changed";
  EXPECT_EQ(list.back(), "changed");
  EXPECT_EQ(first + 0, first);
  first += 0;
  EXPECT_EQ(first, list.begin());
  EXPECT_EQ(first + 2, list.end());
  EXPECT_THROW(first + 3, std::out_of_range);
  EXPECT_EQ(*first, "one");
}

TEST(DLinkedListTest, EmptyAndSingleElementIteratorBoundaries) {
  DLinkedList<int> list;
  EXPECT_THROW(*list.end(), std::out_of_range);
  EXPECT_THROW(++list.begin(), std::out_of_range);
  list.push_back(1);
  auto it = list.begin();
  EXPECT_EQ(*(it++), 1);
  EXPECT_EQ(it, list.end());
  EXPECT_THROW(it++, std::out_of_range);
  list.pop_front();
  EXPECT_EQ(list.begin(), list.end());
}

TEST(DLinkedListTest, BackwardTraversalAndSingleNodeBoundaries) {
  DLinkedList<int> list;
  EXPECT_THROW(--list.end(), std::out_of_range);
  for (int i = 0; i < 100; ++i) {
    list.push_back(i);
  }
  auto it = list.end();
  auto last = it - 1;
  EXPECT_EQ(it, list.end());
  EXPECT_EQ(*last, 99);
  EXPECT_EQ(last - 0, last);
  EXPECT_THROW(last - 100, std::out_of_range);
  for (int i = 99; i >= 0; --i) {
    EXPECT_EQ(*(--it), i);
  }
  EXPECT_EQ(it, list.begin());
  EXPECT_THROW(it--, std::out_of_range);
  list.clear();
  list.push_front(7);
  EXPECT_EQ(*(list.end() - 1), 7);
  list.pop_front();
  EXPECT_THROW(list.back(), std::out_of_range);
}

TEST(DLinkedListTest, AlternatingEndRemovalKeepsLinksValid) {
  DLinkedList<int> list;
  for (int i = 0; i < 10; ++i) {
    list.push_back(i);
  }
  for (int i = 0; i < 5; ++i) {
    EXPECT_EQ(list.front(), i);
    EXPECT_EQ(list.back(), 9 - i);
    EXPECT_EQ(*(list.end() - 1), 9 - i);
    list.pop_front();
    list.pop_back();
  }
  EXPECT_TRUE(list.empty());
  list.push_back(42);
  EXPECT_EQ(*(list.end() - 1), 42);
}
