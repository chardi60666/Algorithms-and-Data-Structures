// Copyright 2026 ADS student project

#ifndef LIB_EXPRESSION_LEXEM_H_
#define LIB_EXPRESSION_LEXEM_H_

#include <cstddef>
#include <stdexcept>
#include <string>

enum TypeLexem {
  Constant, Variable, OpenBrecket, ClosedBrecket,
  Function, Operator, UnOperator
};

struct Lexem {
  std::string name;
  TypeLexem type;
  std::size_t position;
  double value;
  int priority;
  double (*function)(double);

  Lexem(const std::string& name, TypeLexem type, std::size_t position,
        double value = 0, int priority = -1,
        double (*function)(double) = nullptr)
      : name(name), type(type), position(position), value(value),
        priority(priority), function(function) {}
};

[[noreturn]] inline void expression_error(const std::string& stage,
                                         std::size_t position,
                                         const std::string& message) {
  throw std::invalid_argument("Error in " + stage + " at symbol " +
                              std::to_string(position + 1) + ": " + message);
}

#endif  // LIB_EXPRESSION_LEXEM_H_
