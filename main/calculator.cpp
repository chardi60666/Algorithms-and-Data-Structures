// Copyright 2026 ADS student project

#include <cmath>
#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "lib_expression/expression.h"

namespace {
void show_expression(const Expression& expression) {
  std::cout << "\nCurrent expression: "
            << (expression.text().empty() ? "(not set)" : expression.text())
            << "\nVariables: ";
  if (expression.variables().empty()) std::cout << "none";
  for (const auto& variable : expression.variables()) {
    std::cout << variable.first << " = ";
    if (std::isnan(variable.second)) {
      std::cout << '?';
    } else {
      std::cout << variable.second;
    }
    std::cout << "; ";
  }
  std::cout << "\n1. New expression\n2. Set variables\n3. Calculate\n"
               "0. Exit\nYour choice: ";
}
}  // namespace

int main() {
  Expression expression;
  std::cout << std::setprecision(12);
  std::cout << "Variables: a..z. Functions: sin, cos, tg, ctg, abs.\n"
               "Angles are in radians. Use abs(x) and parentheses.\n"
               "Example: x * sin(y + 7) + y * (-abs(z - 17) + 23)\n";
  std::string line;
  while (true) {
    show_expression(expression);
    if (!std::getline(std::cin, line)) break;
    try {
      std::istringstream input(line);
      int choice;
      if (!(input >> choice) || !(input >> std::ws).eof()) {
        throw std::invalid_argument("Enter one menu number");
      }
      if (choice == 0) break;
      if (choice == 1) {
        std::cout << "Input expression: ";
        if (!std::getline(std::cin, line)) break;
        expression.set_text(line);
        std::cout << "Postfix: " << expression.postfix() << '\n';
      } else if (choice == 2) {
        if (expression.text().empty()) {
          throw std::invalid_argument("Create an expression first");
        }
        for (const auto& variable : expression.variables()) {
          std::cout << variable.first << " = ";
          if (!std::getline(std::cin, line)) return 0;
          std::istringstream value_input(line);
          double value;
          if (!(value_input >> value) || !(value_input >> std::ws).eof()) {
            throw std::invalid_argument("Enter one real number for " +
                                        variable.first);
          }
          expression.set_variable(variable.first, value);
        }
      } else if (choice == 3) {
        double result = expression.evaluate();
        std::cout << "Result: " << result << '\n';
      } else {
        throw std::invalid_argument("Choose 0, 1, 2 or 3");
      }
    } catch (const std::exception& error) {
      std::cout << error.what() << '\n';
    }
  }
  return 0;
}
