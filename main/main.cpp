// Copyright 2026 chardi

#include <iostream>
#include "lib_adapters/dstack.h"
#include "lib_adapters/dqueue.h"

int main() {
  std::cout << "1 - stack on DLinkedList\n2 - queue on DLinkedList\n";
  int choice;
  if (!(std::cin >> choice) || choice < 1 || choice > 2) {
    std::cerr << "Invalid choice\n";
    return 1;
  }
  std::cout << "Enter element count (0..10000): ";
  int count;
  if (!(std::cin >> count) || count < 0 || count > 10000) {
    std::cerr << "Invalid count\n";
    return 1;
  }

  DStack<int> stack;
  DQueue<int> queue;
  std::cout << "Enter " << count << " integers: ";
  for (int i = 0; i < count; ++i) {
    int value;
    if (!(std::cin >> value)) {
      std::cerr << "Invalid integer\n";
      return 1;
    }
    if (choice == 1) {
      stack.push(value);
    } else if (choice == 2) {
      queue.push(value);
    }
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
  std::cout << '\n';
  return 0;
}
