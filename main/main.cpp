// Copyright 2026 ADS student project

#include <iostream>
#include <limits>
#include <string>
#include <exception>

#include "lib_list/list.h"
#include "lib_dlinkedlist/dlinkedlist.h"
#include "lib_multistack/multistack.h"
#include "lib_structures/brackets.h"
#include "lib_structures/queue.h"
#include "lib_structures/stack.h"

int run_multistack() {
  std::cout << "Enter stack count and total capacity (1..10000): ";
  int count, capacity;
  if (!(std::cin >> count >> capacity) || count < 1 || capacity < count ||
      capacity > 10000) {
    std::cerr << "Invalid count or capacity\n";
    return 1;
  }
  MultiStack<int> stacks(count, capacity);
  while (true) {
    std::cout << "1 - push, 2 - pop, 3 - top, 4 - state, 0 - exit: ";
    int command;
    if (!(std::cin >> command)) {
      return 1;
    }
    if (command == 0) {
      return 0;
    }
    if (command < 1 || command > 4) {
      std::cout << "Invalid command\n";
      continue;
    }
    try {
      if (command != 4) {
        std::cout << "Stack index (from 0): ";
        int index;
        if (!(std::cin >> index)) {
          return 1;
        }
        if (command == 1) {
          std::cout << "Value: ";
          int value;
          if (!(std::cin >> value)) {
            return 1;
          }
          stacks.push(index, value);
        } else if (command == 2) {
          stacks.pop(index);
        } else {
          std::cout << "Top: " << stacks.top(index) << '\n';
        }
      }
      for (int i = 0; i < count; ++i) {
        std::cout << "Stack " << i << ": size=" << stacks.size(i)
                  << ", capacity=" << stacks.capacity(i);
        if (!stacks.empty(i)) {
          std::cout << ", top=" << stacks.top(i);
        }
        std::cout << '\n';
      }
    } catch (const std::exception& error) {
      std::cout << error.what() << '\n';
    }
  }
}

int main() {
  std::cout << "1 - brackets\n2 - stack\n3 - queue\n4 - list\n"
               "5 - multistack\n6 - doubly linked list\n";
  std::cout << "Choose a task: ";
  int choice;
  if (!(std::cin >> choice) || choice < 1 || choice > 6) {
    std::cerr << "Invalid choice\n";
    return 1;
  }

  if (choice == 5) {
    return run_multistack();
  }

  if (choice == 1) {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Enter a bracket sequence: ";
    std::string text;
    if (!std::getline(std::cin, text)) {
      std::cerr << "Input error\n";
      return 1;
    }
    std::cout << (has_balanced_brackets(text) ? "Correct" : "Incorrect")
              << '\n';
    return 0;
  }

  std::cout << "Enter element count (0..10000): ";
  int count;
  if (!(std::cin >> count) || count < 0 || count > 10000) {
    std::cerr << "Invalid count\n";
    return 1;
  }

  Stack<int> stack;
  Queue<int> queue;
  List<int> list;
  DLinkedList<int> double_list;
  std::cout << "Enter " << count << " integers: ";
  for (int i = 0; i < count; ++i) {
    int value;
    if (!(std::cin >> value)) {
      std::cerr << "Invalid integer\n";
      return 1;
    }
    if (choice == 2) {
      stack.push(value);
    } else if (choice == 3) {
      queue.push(value);
    } else if (choice == 4) {
      list.push_back(value);
    } else {
      double_list.push_back(value);
    }
  }

  if (choice == 6) {
    std::cout << "Forward:";
    for (auto it = double_list.begin(); it != double_list.end(); ++it) {
      std::cout << ' ' << *it;
    }
    std::cout << "\nBackward:";
    for (auto it = double_list.end(); it != double_list.begin();) {
      std::cout << ' ' << *(--it);
    }
    std::cout << '\n';
    return 0;
  }
  std::cout << "Removal order:";
  while (!stack.empty()) {
    std::cout << ' ' << stack.top();
    stack.pop();
  }
  while (!queue.empty()) {
    std::cout << ' ' << queue.front();
    queue.pop();
  }
  while (!list.empty()) {
    std::cout << ' ' << list.front();
    list.pop_front();
  }
  std::cout << '\n';
  return 0;
}
