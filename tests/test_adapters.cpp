// Copyright 2026 chardi

#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <utility>
#include "lib_adapters/dstack.h"
#include "lib_adapters/dqueue.h"

TEST(DAdaptersTest, StackOrderAndEmptyAccess) {
  DStack<int> stack;
  EXPECT_THROW(stack.top(), std::out_of_range);
  EXPECT_THROW(stack.pop(), std::out_of_range);
  for (int i = 0; i < 1000; ++i) stack.push(i);
  for (int i = 999; i >= 0; --i) {
    EXPECT_EQ(stack.top(), i);
    stack.pop();
  }
  EXPECT_TRUE(stack.empty());
}
TEST(DAdaptersTest, QueueOrderAndEmptyAccess) {
  DQueue<int> queue;
  EXPECT_THROW(queue.front(), std::out_of_range);
  EXPECT_THROW(queue.pop(), std::out_of_range);
  for (int i = 0; i < 1000; ++i) queue.push(i);
  for (int i = 0; i < 1000; ++i) {
    EXPECT_EQ(queue.front(), i);
    queue.pop();
  }
  EXPECT_TRUE(queue.empty());
  queue.push(42);
  EXPECT_EQ(queue.front(), 42);
}
TEST(DAdaptersTest, CopiesAreIndependentAndMovesAllowReuse) {
  DStack<std::string> stack;
  stack.push("hello");
  DStack<std::string> duplicate(stack);
  stack.pop();
  EXPECT_EQ(duplicate.top(), "hello");
  DStack<std::string> assigned;
  assigned = duplicate;
  duplicate.pop();
  EXPECT_EQ(assigned.top(), "hello");
  DQueue<std::string> queue;
  queue.push("first");
  DQueue<std::string> other = queue;
  queue.pop();
  EXPECT_EQ(other.front(), "first");
  DQueue<std::string> moved(std::move(other));
  other.push("new");
  EXPECT_EQ(moved.front(), "first");
  EXPECT_EQ(other.front(), "new");
  other = moved;
  moved.pop();
  EXPECT_EQ(other.front(), "first");
}
