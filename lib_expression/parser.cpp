// Copyright 2026 ADS student project

#include "lib_expression/parser.h"

#include <cctype>
#include <cmath>
#include <string>

#include "lib_expression/math_functions.h"

namespace {
bool is_digit(char symbol) { return symbol >= '0' && symbol <= '9'; }

bool is_letter(char symbol) {
  return (symbol >= 'a' && symbol <= 'z') ||
         (symbol >= 'A' && symbol <= 'Z');
}

Lexem read_name(const std::string& name, std::size_t start) {
  if (name.size() == 1 && name[0] >= 'a' && name[0] <= 'z') {
    return Lexem(name, Variable, start);
  }
  double (*function)(double) = nullptr;
  if (name == "sin") function = series::sin;
  if (name == "cos") function = series::cos;
  if (name == "tg") function = series::tg;
  if (name == "ctg") function = series::ctg;
  if (name == "abs") function = series::abs;
  if (!function) {
    expression_error("Parser::parse()", start,
                     "Unknown name '" + name +
                     "'. Use a single letter a..z or sin, cos, tg, ctg, abs");
  }
  return Lexem(name, Function, start, 0, 5, function);
}
}  // namespace

List<Lexem> Parser::parse(const std::string& text) {
  enum class State { Start, Integer, Fraction, Name };
  State state = State::Start;
  List<Lexem> lexems;
  std::size_t position = 0;
  std::size_t start = 0;
  bool has_digit = false;

  while (position <= text.size()) {
    bool at_end = position == text.size();
    char symbol = at_end ? '\0' : text[position];

    if (state == State::Integer || state == State::Fraction) {
      if (!at_end && is_digit(symbol)) {
        has_digit = true;
        ++position;
        continue;
      }
      if (!at_end && symbol == '.') {
        if (state == State::Fraction) {
          expression_error("Parser::parse()", position,
                           "A number cannot contain two decimal points");
        }
        state = State::Fraction;
        ++position;
        continue;
      }
      if (!has_digit) {
        expression_error("Parser::parse()", start,
                         "A decimal point must belong to a number");
      }
      std::string name = text.substr(start, position - start);
      double value;
      try {
        value = std::stod(name);
      } catch (const std::exception&) {
        expression_error("Parser::parse()", start,
                         "Number is outside the supported double range");
      }
      if (!std::isfinite(value)) {
        expression_error("Parser::parse()", start, "Number must be finite");
      }
      lexems.push_back(Lexem(name, Constant, start, value));
      state = State::Start;
      continue;
    }

    if (state == State::Name) {
      if (!at_end && (is_letter(symbol) || is_digit(symbol) || symbol == '_')) {
        ++position;
        continue;
      }
      lexems.push_back(read_name(text.substr(start, position - start), start));
      state = State::Start;
      continue;
    }

    if (at_end) break;
    if (std::isspace(static_cast<unsigned char>(symbol))) {
      ++position;
      continue;
    }
    start = position;
    if (is_digit(symbol) || symbol == '.') {
      state = State::Integer;
      has_digit = false;
      continue;
    }
    if (is_letter(symbol) || symbol == '_') {
      state = State::Name;
      ++position;
      continue;
    }

    std::string name(1, symbol);
    if (symbol == '(' || symbol == ')') {
      lexems.push_back(Lexem(name, symbol == '(' ? OpenBrecket : ClosedBrecket,
                             position));
    } else if (symbol == '+' || symbol == '-' || symbol == '*' ||
               symbol == '/' || symbol == '^') {
      int priority = 1;
      if (symbol == '*' || symbol == '/') priority = 2;
      if (symbol == '^') priority = 4;
      lexems.push_back(Lexem(name, Operator, position, 0, priority));
    } else {
      expression_error("Parser::parse()", position,
                       "Unsupported character '" + name + "'");
    }
    ++position;
  }
  if (lexems.empty()) {
    expression_error("Parser::parse()", 0, "The expression is empty");
  }
  return lexems;
}
