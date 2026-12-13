// Copyright 2026 ADS student project

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>

#include "lib_adapters/dqueue.h"
#include "lib_adapters/dstack.h"

TEST(DStackTest, RemovesLastPushedFirst) {
  DStack<int> stack;
  EXPECT_TRUE(stack.empty());
  stack.push(10);
  stack.push(20);
  EXPECT_EQ(stack.size(), 2u);
  EXPECT_EQ(stack.top(), 20);
  stack.pop();
  EXPECT_EQ(stack.top(), 10);
  stack.pop();
  EXPECT_TRUE(stack.empty());
}

TEST(DStackTest, RejectsOperationsOnEmptyStack) {
  DStack<int> stack;
  EXPECT_THROW(stack.top(), std::out_of_range);
  EXPECT_THROW(stack.pop(), std::out_of_range);
}

TEST(DQueueTest, RemovesFirstPushedFirst) {
  DQueue<int> queue;
  EXPECT_TRUE(queue.empty());
  queue.push(10);
  queue.push(20);
  EXPECT_EQ(queue.size(), 2u);
  EXPECT_EQ(queue.front(), 10);
  queue.pop();
  queue.push(30);
  EXPECT_EQ(queue.front(), 20);
  queue.pop();
  EXPECT_EQ(queue.front(), 30);
  queue.pop();
  EXPECT_TRUE(queue.empty());
}

TEST(DQueueTest, RejectsOperationsOnEmptyQueue) {
  DQueue<int> queue;
  EXPECT_THROW(queue.front(), std::out_of_range);
  EXPECT_THROW(queue.pop(), std::out_of_range);
}



TEST(DStackTest, SingleElementCanBeReadRepeatedly) {
  DStack<int> values;
  values.push(42);
  const DStack<int>& view = values;
  EXPECT_EQ(view.top(), 42);
  EXPECT_EQ(view.top(), 42);
  EXPECT_EQ(view.size(), 1u);
  EXPECT_FALSE(view.empty());
  values.pop();
  EXPECT_EQ(values.size(), 0u);
  EXPECT_THROW(values.top(), std::out_of_range);
  EXPECT_THROW(values.pop(), std::out_of_range);
}

TEST(DStackTest, ReusesStorageAfterBecomingEmpty) {
  DStack<int> values;
  for (int i = 0; i < 100; ++i) {
    values.push(i);
    EXPECT_EQ(values.top(), i);
    EXPECT_EQ(values.size(), 1u);
    values.pop();
    EXPECT_TRUE(values.empty());
  }
}

TEST(DStackTest, PreservesOrderForManyElements) {
  DStack<int> values;
  for (int i = 0; i < 1000; ++i) {
    values.push(i);
  }
  for (int i = 0; i < 1000; ++i) {
    EXPECT_EQ(values.top(), 999 - i);
    EXPECT_EQ(values.size(), static_cast<std::size_t>(1000 - i));
    values.pop();
  }
  EXPECT_TRUE(values.empty());
}

TEST(DStackTest, CopiesAndAssignmentsAreIndependent) {
  DStack<int> original;
  original.push(10);
  original.push(20);
  DStack<int> duplicate(original);
  DStack<int> assigned;
  assigned.push(99);
  assigned = original;
  original.pop();
  EXPECT_EQ(duplicate.size(), 2u);
  EXPECT_EQ(assigned.size(), 2u);
  EXPECT_EQ(duplicate.top(), 20);
  assigned.pop();
  EXPECT_EQ(duplicate.size(), 2u);
  EXPECT_EQ(assigned.size(), 1u);
  DStack<int> empty;
  assigned = empty;
  EXPECT_TRUE(assigned.empty());
}

TEST(DStackTest, MovesPreserveOrderAndAllowSourceReuse) {
  DStack<int> original;
  original.push(10);
  original.push(20);
  DStack<int> moved(std::move(original));
  EXPECT_TRUE(original.empty());
  original.push(30);
  EXPECT_EQ(original.top(), 30);
  DStack<int> assigned;
  assigned.push(99);
  assigned = std::move(moved);
  EXPECT_TRUE(moved.empty());
  EXPECT_EQ(assigned.top(), 20);
  assigned.pop();
  EXPECT_EQ(assigned.top(), 10);
}

TEST(DStackTest, SupportsStringsAndMixedOperations) {
  DStack<std::string> values;
  values.push("first");
  values.push("second");
  values.pop();
  values.push("third");
  EXPECT_EQ(values.top(), "third");
  values.pop();
  EXPECT_EQ(values.top(), "first");
  values.pop();
  EXPECT_TRUE(values.empty());
}

TEST(DQueueTest, SingleElementCanBeReadRepeatedly) {
  DQueue<int> values;
  values.push(42);
  const DQueue<int>& view = values;
  EXPECT_EQ(view.front(), 42);
  EXPECT_EQ(view.front(), 42);
  EXPECT_EQ(view.size(), 1u);
  EXPECT_FALSE(view.empty());
  values.pop();
  EXPECT_EQ(values.size(), 0u);
  EXPECT_THROW(values.front(), std::out_of_range);
  EXPECT_THROW(values.pop(), std::out_of_range);
}

TEST(DQueueTest, ReusesStorageAfterBecomingEmpty) {
  DQueue<int> values;
  for (int i = 0; i < 100; ++i) {
    values.push(i);
    EXPECT_EQ(values.front(), i);
    EXPECT_EQ(values.size(), 1u);
    values.pop();
    EXPECT_TRUE(values.empty());
  }
}

TEST(DQueueTest, PreservesOrderForManyElements) {
  DQueue<int> values;
  for (int i = 0; i < 1000; ++i) {
    values.push(i);
  }
  for (int i = 0; i < 1000; ++i) {
    EXPECT_EQ(values.front(), i);
    EXPECT_EQ(values.size(), static_cast<std::size_t>(1000 - i));
    values.pop();
  }
  EXPECT_TRUE(values.empty());
}

TEST(DQueueTest, CopiesAndAssignmentsAreIndependent) {
  DQueue<int> original;
  original.push(10);
  original.push(20);
  DQueue<int> duplicate(original);
  DQueue<int> assigned;
  assigned.push(99);
  assigned = original;
  original.pop();
  EXPECT_EQ(duplicate.size(), 2u);
  EXPECT_EQ(assigned.size(), 2u);
  EXPECT_EQ(duplicate.front(), 10);
  assigned.pop();
  EXPECT_EQ(duplicate.size(), 2u);
  EXPECT_EQ(assigned.size(), 1u);
  DQueue<int> empty;
  assigned = empty;
  EXPECT_TRUE(assigned.empty());
}

TEST(DQueueTest, MovesPreserveOrderAndAllowSourceReuse) {
  DQueue<int> original;
  original.push(10);
  original.push(20);
  DQueue<int> moved(std::move(original));
  EXPECT_TRUE(original.empty());
  original.push(30);
  EXPECT_EQ(original.front(), 30);
  DQueue<int> assigned;
  assigned.push(99);
  assigned = std::move(moved);
  EXPECT_TRUE(moved.empty());
  EXPECT_EQ(assigned.front(), 10);
  assigned.pop();
  EXPECT_EQ(assigned.front(), 20);
}

TEST(DQueueTest, SupportsStringsAndMixedOperations) {
  DQueue<std::string> values;
  values.push("first");
  values.push("second");
  values.pop();
  values.push("third");
  EXPECT_EQ(values.front(), "second");
  values.pop();
  EXPECT_EQ(values.front(), "third");
  values.pop();
  EXPECT_TRUE(values.empty());
}

TEST(DStackTest, SelfAssignmentAndEmptyMoveAreSafe) {
  DStack<int> values;
  DStack<int> moved(std::move(values));
  EXPECT_TRUE(moved.empty());
  values.push(10);
  auto* alias = &values;
  values = *alias;
  values = std::move(*alias);
  EXPECT_EQ(values.top(), 10);
  values = moved;
  EXPECT_TRUE(values.empty());
  moved.push(20);
  values = std::move(moved);
  EXPECT_EQ(values.top(), 20);
  moved.push(30);
  EXPECT_EQ(moved.top(), 30);
}
TEST(DQueueTest, SelfAssignmentAndEmptyMoveAreSafe) {
  DQueue<int> values;
  DQueue<int> moved(std::move(values));
  EXPECT_TRUE(moved.empty());
  values.push(10);
  auto* alias = &values;
  values = *alias;
  values = std::move(*alias);
  EXPECT_EQ(values.front(), 10);
  values = moved;
  EXPECT_TRUE(values.empty());
  moved.push(20);
  values = std::move(moved);
  EXPECT_EQ(values.front(), 20);
  moved.push(30);
  EXPECT_EQ(moved.front(), 30);
}
