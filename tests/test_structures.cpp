// Copyright 2026 ADS student project

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>

#include "lib_structures/brackets.h"
#include "lib_structures/queue.h"
#include "lib_structures/stack.h"

TEST(StackTest, RemovesLastPushedFirst) {
  Stack<int> stack;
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

TEST(StackTest, RejectsOperationsOnEmptyStack) {
  Stack<int> stack;
  EXPECT_THROW(stack.top(), std::out_of_range);
  EXPECT_THROW(stack.pop(), std::out_of_range);
}

TEST(QueueTest, RemovesFirstPushedFirst) {
  Queue<int> queue;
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

TEST(QueueTest, RejectsOperationsOnEmptyQueue) {
  Queue<int> queue;
  EXPECT_THROW(queue.front(), std::out_of_range);
  EXPECT_THROW(queue.pop(), std::out_of_range);
}

TEST(BracketsTest, AcceptsBalancedText) {
  EXPECT_TRUE(has_balanced_brackets(""));
  EXPECT_TRUE(has_balanced_brackets("a + {b * [c + (d)]}"));
}

TEST(BracketsTest, RejectsInvalidOrderAndMissingPairs) {
  EXPECT_FALSE(has_balanced_brackets("([)]"));
  EXPECT_FALSE(has_balanced_brackets("]"));
  EXPECT_FALSE(has_balanced_brackets("{"));
}

TEST(StackTest, SingleElementCanBeReadRepeatedly) {
  Stack<int> values;
  values.push(42);
  const Stack<int>& view = values;
  EXPECT_EQ(view.top(), 42);
  EXPECT_EQ(view.top(), 42);
  EXPECT_EQ(view.size(), 1u);
  EXPECT_FALSE(view.empty());
  values.pop();
  EXPECT_EQ(values.size(), 0u);
  EXPECT_THROW(values.top(), std::out_of_range);
  EXPECT_THROW(values.pop(), std::out_of_range);
}

TEST(StackTest, ReusesStorageAfterBecomingEmpty) {
  Stack<int> values;
  for (int i = 0; i < 100; ++i) {
    values.push(i);
    EXPECT_EQ(values.top(), i);
    EXPECT_EQ(values.size(), 1u);
    values.pop();
    EXPECT_TRUE(values.empty());
  }
}

TEST(StackTest, PreservesOrderForManyElements) {
  Stack<int> values;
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

TEST(StackTest, CopiesAndAssignmentsAreIndependent) {
  Stack<int> original;
  original.push(10);
  original.push(20);
  Stack<int> duplicate(original);
  Stack<int> assigned;
  assigned.push(99);
  assigned = original;
  original.pop();
  EXPECT_EQ(duplicate.size(), 2u);
  EXPECT_EQ(assigned.size(), 2u);
  EXPECT_EQ(duplicate.top(), 20);
  assigned.pop();
  EXPECT_EQ(duplicate.size(), 2u);
  EXPECT_EQ(assigned.size(), 1u);
  Stack<int> empty;
  assigned = empty;
  EXPECT_TRUE(assigned.empty());
}

TEST(StackTest, MovesPreserveOrderAndAllowSourceReuse) {
  Stack<int> original;
  original.push(10);
  original.push(20);
  Stack<int> moved(std::move(original));
  EXPECT_TRUE(original.empty());
  original.push(30);
  EXPECT_EQ(original.top(), 30);
  Stack<int> assigned;
  assigned.push(99);
  assigned = std::move(moved);
  EXPECT_TRUE(moved.empty());
  EXPECT_EQ(assigned.top(), 20);
  assigned.pop();
  EXPECT_EQ(assigned.top(), 10);
}

TEST(StackTest, SupportsStringsAndMixedOperations) {
  Stack<std::string> values;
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

TEST(QueueTest, SingleElementCanBeReadRepeatedly) {
  Queue<int> values;
  values.push(42);
  const Queue<int>& view = values;
  EXPECT_EQ(view.front(), 42);
  EXPECT_EQ(view.front(), 42);
  EXPECT_EQ(view.size(), 1u);
  EXPECT_FALSE(view.empty());
  values.pop();
  EXPECT_EQ(values.size(), 0u);
  EXPECT_THROW(values.front(), std::out_of_range);
  EXPECT_THROW(values.pop(), std::out_of_range);
}

TEST(QueueTest, ReusesStorageAfterBecomingEmpty) {
  Queue<int> values;
  for (int i = 0; i < 100; ++i) {
    values.push(i);
    EXPECT_EQ(values.front(), i);
    EXPECT_EQ(values.size(), 1u);
    values.pop();
    EXPECT_TRUE(values.empty());
  }
}

TEST(QueueTest, PreservesOrderForManyElements) {
  Queue<int> values;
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

TEST(QueueTest, CopiesAndAssignmentsAreIndependent) {
  Queue<int> original;
  original.push(10);
  original.push(20);
  Queue<int> duplicate(original);
  Queue<int> assigned;
  assigned.push(99);
  assigned = original;
  original.pop();
  EXPECT_EQ(duplicate.size(), 2u);
  EXPECT_EQ(assigned.size(), 2u);
  EXPECT_EQ(duplicate.front(), 10);
  assigned.pop();
  EXPECT_EQ(duplicate.size(), 2u);
  EXPECT_EQ(assigned.size(), 1u);
  Queue<int> empty;
  assigned = empty;
  EXPECT_TRUE(assigned.empty());
}

TEST(QueueTest, MovesPreserveOrderAndAllowSourceReuse) {
  Queue<int> original;
  original.push(10);
  original.push(20);
  Queue<int> moved(std::move(original));
  EXPECT_TRUE(original.empty());
  original.push(30);
  EXPECT_EQ(original.front(), 30);
  Queue<int> assigned;
  assigned.push(99);
  assigned = std::move(moved);
  EXPECT_TRUE(moved.empty());
  EXPECT_EQ(assigned.front(), 10);
  assigned.pop();
  EXPECT_EQ(assigned.front(), 20);
}

TEST(QueueTest, SupportsStringsAndMixedOperations) {
  Queue<std::string> values;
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
TEST(ArrayStorageTest, RingWrapGrowAndCopyPreserveOrder) {
  Queue<int> queue;
  for (int i = 0; i < 4; ++i) queue.push(i);
  queue.pop();
  queue.pop();
  for (int i = 4; i < 50; ++i) queue.push(i);
  Queue<int> duplicate(queue);
  Queue<int> assigned;
  assigned = duplicate;
  for (int i = 2; i < 50; ++i) {
    EXPECT_EQ(queue.front(), i);
    EXPECT_EQ(duplicate.front(), i);
    EXPECT_EQ(assigned.front(), i);
    queue.pop();
    duplicate.pop();
    assigned.pop();
  }
  queue.push(100);
  EXPECT_EQ(queue.front(), 100);
}
TEST(ArrayStorageTest, StackGrowthAndAliasing) {
  Stack<int> stack;
  for (int i = 0; i < 4; ++i) stack.push(i);
  stack.push(stack.top());
  EXPECT_EQ(stack.top(), 3);
  Stack<int> duplicate(stack);
  stack.pop();
  stack.pop();
  EXPECT_EQ(duplicate.size(), 5u);
  EXPECT_EQ(stack.top(), 2);
}
TEST(ArrayStorageTest, RingGrowthAcceptsOwnElement) {
  Queue<int> queue;
  for (int i = 0; i < 4; ++i) queue.push(i);
  queue.push(queue.front());
  for (int i = 0; i < 4; ++i) queue.pop();
  EXPECT_EQ(queue.front(), 0);
}

TEST(StackTest, SelfAssignmentAndEmptyMoveAreSafe) {
  Stack<int> values;
  Stack<int> moved(std::move(values));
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
TEST(QueueTest, SelfAssignmentAndEmptyMoveAreSafe) {
  Queue<int> values;
  Queue<int> moved(std::move(values));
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

TEST(ArrayStorageTest, CopiesWrappedQueueWithoutChangingOrder) {
  Queue<int> values;
  for (int i = 0; i < 4; ++i) values.push(i);
  values.pop();
  values.pop();
  values.push(4);
  values.push(5);
  Queue<int> duplicate(values);
  Queue<int> assigned;
  assigned.push(99);
  assigned = values;
  for (int i = 2; i < 6; ++i) {
    EXPECT_EQ(values.front(), i);
    EXPECT_EQ(duplicate.front(), i);
    EXPECT_EQ(assigned.front(), i);
    values.pop();
    duplicate.pop();
    assigned.pop();
  }
}

TEST(ArrayStorageTest, QueueWrapsRepeatedlyWithMixedOperations) {
  Queue<int> values;
  int next = 0;
  for (int round = 0; round < 200; ++round) {
    values.push(next++);
    values.push(next++);
    if (round == 0) continue;
    for (int i = 0; i < 2; ++i) {
      EXPECT_EQ(values.front(), (round - 1) * 2 + i);
      values.pop();
    }
    EXPECT_EQ(values.size(), 2u);
  }
  EXPECT_EQ(values.front(), 398);
}
