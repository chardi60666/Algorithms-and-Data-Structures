// Copyright 2026 ADS student project

#include "lib_expression/expression.h"

#include <cmath>
#include <limits>
#include <string>
#include <utility>
#include <vector>

#include "lib_expression/parser.h"
#include "lib_structures/stack.h"

List<Lexem> Expression::build_postfix(List<Lexem>* lexems,
                                     std::size_t text_length) {
  List<Lexem> result;
  Stack<Lexem> operators;
  bool need_operand = true;
  bool allow_minus = true;
  bool need_open = false;

  for (Lexem lexem : *lexems) {
    if (need_open && lexem.type != OpenBrecket) {
      expression_error("Expression::build_postfix()", lexem.position,
                       "A function name must be followed by '('");
    }
    if (lexem.type == Constant || lexem.type == Variable) {
      if (!need_operand) {
        expression_error("Expression::build_postfix()", lexem.position,
                         "Missing operator before '" + lexem.name + "'");
      }
      result.push_back(lexem);
      need_operand = false;
      allow_minus = false;
    } else if (lexem.type == Function || lexem.type == OpenBrecket) {
      if (!need_operand) {
        expression_error("Expression::build_postfix()", lexem.position,
                         "Missing operator before '" + lexem.name + "'");
      }
      operators.push(lexem);
      need_open = lexem.type == Function;
      allow_minus = lexem.type == OpenBrecket;
    } else if (lexem.type == ClosedBrecket) {
      if (need_operand) {
        expression_error("Expression::build_postfix()", lexem.position,
                         "Missing operand before ')' or empty parentheses");
      }
      while (!operators.empty() && operators.top().type != OpenBrecket) {
        result.push_back(operators.top());
        operators.pop();
      }
      if (operators.empty()) {
        expression_error("Expression::build_postfix()", lexem.position,
                         "Closing parenthesis has no matching '('");
      }
      operators.pop();
      if (!operators.empty() && operators.top().type == Function) {
        result.push_back(operators.top());
        operators.pop();
      }
      need_operand = false;
      allow_minus = false;
    } else if (need_operand) {
      if (lexem.name != "-" || !allow_minus) {
        expression_error("Expression::build_postfix()", lexem.position,
                         "Expected an operand; put a negative operand in ()");
      }
      lexem.type = UnOperator;
      lexem.name = "neg";
      lexem.priority = 3;
      operators.push(lexem);
      allow_minus = false;
    } else {
      while (!operators.empty() && operators.top().type != OpenBrecket &&
             (operators.top().priority > lexem.priority ||
              (operators.top().priority == lexem.priority &&
               lexem.name != "^"))) {
        result.push_back(operators.top());
        operators.pop();
      }
      operators.push(lexem);
      need_operand = true;
      allow_minus = false;
    }
  }
  if (need_operand || need_open) {
    expression_error("Expression::build_postfix()", text_length,
                     "The expression ends before an operand or function call");
  }
  while (!operators.empty()) {
    if (operators.top().type == OpenBrecket) {
      expression_error("Expression::build_postfix()", operators.top().position,
                       "Opening parenthesis has no matching ')'");
    }
    result.push_back(operators.top());
    operators.pop();
  }
  return result;
}

void Expression::set_text(const std::string& text) {
  List<Lexem> lexems = Parser::parse(text);
  List<Lexem> postfix = build_postfix(&lexems, text.size());
  std::vector<std::pair<std::string, double>> variables;
  for (const Lexem& lexem : lexems) {
    if (lexem.type != Variable) continue;
    bool found = false;
    for (const auto& variable : variables) {
      if (variable.first == lexem.name) found = true;
    }
    if (!found) {
      variables.push_back({lexem.name,
                           std::numeric_limits<double>::quiet_NaN()});
    }
  }
  text_ = text;
  lexems_ = std::move(lexems);
  postfix_ = std::move(postfix);
  variables_ = std::move(variables);
}

void Expression::set_variable(const std::string& name, double value) {
  if (!std::isfinite(value)) {
    throw std::invalid_argument("The variable value must be finite");
  }
  for (auto& variable : variables_) {
    if (variable.first == name) {
      variable.second = value;
      return;
    }
  }
  throw std::invalid_argument("Variable '" + name +
                              "' is not in the expression");
}

double Expression::variable_value(const Lexem& lexem) const {
  for (const auto& variable : variables_) {
    if (variable.first == lexem.name && std::isfinite(variable.second)) {
      return variable.second;
    }
  }
  expression_error("Expression::evaluate()", lexem.position,
                   "Variable '" + lexem.name + "' has no value");
}

double Expression::evaluate() {
  if (postfix_.empty()) {
    throw std::invalid_argument("Create an expression first");
  }
  Stack<Lexem> values;
  for (const Lexem& lexem : postfix_) {
    if (lexem.type == Constant || lexem.type == Variable) {
      double value = lexem.type == Constant ? lexem.value :
                                             variable_value(lexem);
      values.push(Lexem(lexem.name, Constant, lexem.position, value));
      continue;
    }
    std::size_t operands = lexem.type == Operator ? 2 : 1;
    if (values.size() < operands) {
      expression_error("Expression::evaluate()", lexem.position,
                       "Not enough operands in postfix notation");
    }
    double right = values.top().value;
    values.pop();
    double result = 0;
    try {
      if (lexem.type == Function) {
        result = lexem.function(right);
      } else if (lexem.type == UnOperator) {
        result = -right;
      } else {
        double left = values.top().value;
        values.pop();
        if (lexem.name == "+") result = left + right;
        if (lexem.name == "-") result = left - right;
        if (lexem.name == "*") result = left * right;
        if (lexem.name == "/") {
          if (right == 0) throw std::domain_error("Division by zero");
          result = left / right;
        }
        if (lexem.name == "^") {
          if ((left == 0 && right <= 0) ||
              (left < 0 && right != std::trunc(right))) {
            throw std::domain_error("Power is undefined in real numbers");
          }
          result = std::pow(left, right);
        }
      }
      if (!std::isfinite(result)) {
        throw std::overflow_error("Result is outside the finite double range");
      }
    } catch (const std::exception& error) {
      expression_error("Expression::evaluate()", lexem.position, error.what());
    }
    values.push(Lexem("result", Constant, lexem.position, result));
  }
  if (values.size() != 1) {
    throw std::logic_error("Postfix evaluation must leave exactly one value");
  }
  return values.top().value;
}

std::string Expression::postfix() {
  std::string result;
  for (const Lexem& lexem : postfix_) {
    if (!result.empty()) result += ' ';
    result += lexem.name;
  }
  return result;
}
