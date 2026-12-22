// Copyright 2026 ADS student project
#include <iostream>
#include <stdexcept>

#include "lib_dsu/dsu.h"

int main() {
  int count = 0;
  std::cout << "Number of elements: ";
  if (!(std::cin >> count) || count < 0) {
    std::cerr << "Invalid size\n";
    return 1;
  }
  DSU dsu(count);
  std::cout << "1 - unite, 2 - find, 0 - exit\n";
  int command = 0;
  while (std::cin >> command && command != 0) {
    try {
      std::size_t first = 0;
      if (command == 1) {
        std::size_t second = 0;
        if (!(std::cin >> first >> second)) return 1;
        dsu.unite(first, second);
      } else if (command == 2) {
        if (!(std::cin >> first)) return 1;
        std::cout << dsu.find(first) << '\n';
      } else {
        std::cout << "Unknown command\n";
      }
    } catch (const std::out_of_range& error) {
      std::cout << error.what() << '\n';
    }
  }
}
