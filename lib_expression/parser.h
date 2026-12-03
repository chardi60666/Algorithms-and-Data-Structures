// Copyright 2026 ADS student project

#ifndef LIB_EXPRESSION_PARSER_H_
#define LIB_EXPRESSION_PARSER_H_

#include <string>

#include "lib_expression/lexem.h"
#include "lib_list/list.h"

class Parser {
 public:
  static List<Lexem> parse(const std::string& text);
};

#endif  // LIB_EXPRESSION_PARSER_H_
