// Copyright 2026 ADS student project

#ifndef LIB_EXPRESSION_EXPRESSION_H_
#define LIB_EXPRESSION_EXPRESSION_H_

#include <string>
#include <utility>
#include <vector>

#include "lib_expression/lexem.h"
#include "lib_list/list.h"

class Expression {
 public:
  Expression() = default;
  explicit Expression(const std::string& text) { set_text(text); }

  void set_text(const std::string& text);
  void set_variable(const std::string& name, double value);
  double evaluate();
  std::string postfix();

  const std::string& text() const { return text_; }
  const std::vector<std::pair<std::string, double>>& variables() const {
    return variables_;
  }

 private:
  static List<Lexem> build_postfix(List<Lexem>* lexems,
                                 std::size_t text_length);
  double variable_value(const Lexem& lexem) const;

  std::string text_;
  List<Lexem> lexems_;
  List<Lexem> postfix_;
  std::vector<std::pair<std::string, double>> variables_;
};

#endif  // LIB_EXPRESSION_EXPRESSION_H_
