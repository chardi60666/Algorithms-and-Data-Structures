// Copyright 2026 ADS student project

#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>

#include "lib_expression/expression.h"
#include "lib_expression/math_functions.h"
#include "lib_expression/parser.h"

TEST(ParserTest, RecognizesEveryLexemKindAndSourcePosition) {
  auto tokens = Parser::parse(" x + sin(2.5) ");
  ASSERT_EQ(tokens.size(), 6u);
  auto it = tokens.begin();
  EXPECT_EQ((*it).name, "x");
  EXPECT_EQ((*it).type, Variable);
  EXPECT_EQ((*it).position, 1u);
  ++it;
  EXPECT_EQ((*it).type, Operator);
  EXPECT_EQ((*it).priority, 1);
  ++it;
  EXPECT_EQ((*it).type, Function);
  ASSERT_NE((*it).function, nullptr);
  EXPECT_NEAR((*it).function(0), 0, 1e-14);
  ++it;
  EXPECT_EQ((*it).type, OpenBrecket);
  ++it;
  EXPECT_EQ((*it).type, Constant);
  EXPECT_DOUBLE_EQ((*it).value, 2.5);
  ++it;
  EXPECT_EQ((*it).type, ClosedBrecket);
}

TEST(ParserTest, AcceptsDecimalFormsAndWhitespace) {
  auto tokens = Parser::parse("\t.5 + 2. + 003.25\n");
  EXPECT_DOUBLE_EQ(tokens.front().value, 0.5);
  EXPECT_DOUBLE_EQ((*(tokens.begin() + 2)).value, 2);
  EXPECT_DOUBLE_EQ(tokens.back().value, 3.25);
}

TEST(ParserTest, RejectsInvalidNames) {
  for (const std::string text : {"Sin(x)", "x4", "x_1", "xy", "X", "_x",
                                "sqrt(x)", "sin2(x)", "pi", "1e3"}) {
    SCOPED_TRACE(text);
    EXPECT_THROW(Parser::parse(text), std::invalid_argument);
  }
}

TEST(ParserTest, RejectsInvalidCharactersAndNumbers) {
  for (const std::string text : {"3.14.3", ".", "1..2", "x&y", "x%y",
                                "$x", "[2]", "|x|", "1,5", "", "  "}) {
    SCOPED_TRACE(text);
    EXPECT_THROW(Parser::parse(text), std::invalid_argument);
  }
  EXPECT_THROW(Parser::parse(std::string(400, '9')), std::invalid_argument);
}

TEST(ParserTest, ErrorIncludesStagePositionAndReason) {
  try {
    Parser::parse("3.14.3");
    FAIL() << "Expected a parsing error";
  } catch (const std::invalid_argument& error) {
    std::string message = error.what();
    EXPECT_NE(message.find("Parser::parse()"), std::string::npos);
    EXPECT_NE(message.find("symbol 5:"), std::string::npos);
    EXPECT_NE(message.find("two decimal points"), std::string::npos);
  }
}

TEST(ExpressionTest, BuildsPostfixWithPrecedenceAndParentheses) {
  Expression expression("2 + 3 * (4 - 1)");
  EXPECT_EQ(expression.postfix(), "2 3 4 1 - * +");
  EXPECT_DOUBLE_EQ(expression.evaluate(), 11);
  expression.set_text("(2 + 3) * 4");
  EXPECT_DOUBLE_EQ(expression.evaluate(), 20);
}

TEST(ExpressionTest, BinaryOperatorsHaveCorrectOperandOrder) {
  Expression expression("20 / 5 / 2 + 10 - 3 - 2");
  EXPECT_DOUBLE_EQ(expression.evaluate(), 7);
  expression.set_text("2 - 7");
  EXPECT_DOUBLE_EQ(expression.evaluate(), -5);
}

TEST(ExpressionTest, PowerIsRightAssociative) {
  Expression expression("2^3^2");
  EXPECT_EQ(expression.postfix(), "2 3 2 ^ ^");
  EXPECT_DOUBLE_EQ(expression.evaluate(), 512);
  expression.set_text("(2^3)^2");
  EXPECT_DOUBLE_EQ(expression.evaluate(), 64);
}

TEST(ExpressionTest, UnaryMinusHasLowerPriorityThanPower) {
  Expression expression("-2^2");
  EXPECT_EQ(expression.postfix(), "2 2 ^ neg");
  EXPECT_DOUBLE_EQ(expression.evaluate(), -4);
  expression.set_text("(-2)^2");
  EXPECT_DOUBLE_EQ(expression.evaluate(), 4);
  expression.set_text("2^(-3)");
  EXPECT_DOUBLE_EQ(expression.evaluate(), 0.125);
  expression.set_text("-(-3) + 2 * (-4)");
  EXPECT_DOUBLE_EQ(expression.evaluate(), -5);
}

TEST(ExpressionTest, RejectsConsecutiveOperators) {
  for (const std::string text : {"1++2", "1*+2", "1+-2", "1--2", "--2",
                                "2*-3", "2^-3", "+2", "3//2", "2^^3"}) {
    SCOPED_TRACE(text);
    EXPECT_THROW((Expression(text)), std::invalid_argument);
  }
}

TEST(ExpressionTest, RejectsMissingOperatorsAndInvalidCalls) {
  for (const std::string text : {"2x", "2(3)", "(2)3", "(1)(2)", "x y",
                                "sin x", "sin", "cos()", "sin(1,2)",
                                "abs(2)sin(3)", "sin cos(x)", "sin-2"}) {
    SCOPED_TRACE(text);
    EXPECT_THROW((Expression(text)), std::invalid_argument);
  }
}

TEST(ExpressionTest, RejectsUnmatchedBracketsAndMissingOperands) {
  for (const std::string text : {"(1+2", "1+2)", "()", "1+", "(2*)",
                                "*2", "sin(", "-", ")(", "(2+)3"}) {
    SCOPED_TRACE(text);
    EXPECT_THROW((Expression(text)), std::invalid_argument);
  }
}

TEST(ExpressionTest, SyntaxErrorPointsToMissingOperand) {
  try {
    Expression expression("x + y * (x^2 - 16*)x");
    FAIL() << "Expected a syntax error";
  } catch (const std::invalid_argument& error) {
    std::string message = error.what();
    EXPECT_NE(message.find("Expression::build_postfix()"), std::string::npos);
    EXPECT_NE(message.find("symbol 19:"), std::string::npos);
    EXPECT_NE(message.find("Missing operand"), std::string::npos);
  }
}

TEST(ExpressionTest, VariableListContainsUniqueNamesInEncounterOrder) {
  Expression expression("y + x*y + z");
  ASSERT_EQ(expression.variables().size(), 3u);
  EXPECT_EQ(expression.variables()[0].first, "y");
  EXPECT_EQ(expression.variables()[1].first, "x");
  EXPECT_EQ(expression.variables()[2].first, "z");
  EXPECT_TRUE(std::isnan(expression.variables()[0].second));
  expression.set_variable("x", 2);
  expression.set_variable("y", 3);
  expression.set_variable("z", 4);
  EXPECT_DOUBLE_EQ(expression.evaluate(), 13);
}

TEST(ExpressionTest, ReportsUnsetVariablesAndRejectsUnknownOnes) {
  Expression expression("2 + x");
  EXPECT_THROW(expression.evaluate(), std::invalid_argument);
  EXPECT_THROW(expression.set_variable("y", 2), std::invalid_argument);
  EXPECT_THROW(expression.set_variable("x_1", 2), std::invalid_argument);
  EXPECT_THROW(expression.set_variable("x", INFINITY), std::invalid_argument);
  EXPECT_THROW(expression.set_variable("x", NAN), std::invalid_argument);
  expression.set_variable("x", 4);
  EXPECT_DOUBLE_EQ(expression.evaluate(), 6);
  expression.set_variable("x", -2);
  EXPECT_DOUBLE_EQ(expression.evaluate(), 0);
}

TEST(ExpressionTest, ReplacingExpressionResetsVariableValues) {
  Expression expression("x + 1");
  expression.set_variable("x", 2);
  expression.set_text("x * 3");
  EXPECT_THROW(expression.evaluate(), std::invalid_argument);
  expression.set_variable("x", 4);
  EXPECT_DOUBLE_EQ(expression.evaluate(), 12);
  expression.set_text("7");
  EXPECT_TRUE(expression.variables().empty());
  EXPECT_DOUBLE_EQ(expression.evaluate(), 7);
}

TEST(ExpressionTest, InvalidReplacementPreservesPreviousExpression) {
  Expression expression("x + 1");
  expression.set_variable("x", 2);
  EXPECT_THROW(expression.set_text("1+"), std::invalid_argument);
  EXPECT_EQ(expression.text(), "x + 1");
  EXPECT_DOUBLE_EQ(expression.evaluate(), 3);
  EXPECT_THROW(expression.set_text("3.2.1"), std::invalid_argument);
  EXPECT_DOUBLE_EQ(expression.evaluate(), 3);
}

TEST(ExpressionTest, SupportsNestedFunctionsAndRequiredExample) {
  Expression expression("abs(-cos(sin(0))) + tg(0) + ctg(1)");
  EXPECT_NEAR(expression.evaluate(), 1 + 1 / std::tan(1.0), 1e-12);
  expression.set_text("x * sin(y + 7) + y * (-abs(z - 17) + 23)");
  expression.set_variable("x", 2);
  expression.set_variable("y", 1);
  expression.set_variable("z", 20);
  EXPECT_NEAR(expression.evaluate(), 2 * std::sin(8.0) + 20, 1e-12);
}

TEST(ExpressionTest, DetectsDivisionByZeroWithSourcePosition) {
  Expression expression("1 / (x - 2)");
  expression.set_variable("x", 2);
  try {
    expression.evaluate();
    FAIL() << "Expected division by zero";
  } catch (const std::invalid_argument& error) {
    std::string message = error.what();
    EXPECT_NE(message.find("symbol 3:"), std::string::npos);
    EXPECT_NE(message.find("Division by zero"), std::string::npos);
  }
  expression.set_variable("x", 3);
  EXPECT_DOUBLE_EQ(expression.evaluate(), 1);
}

TEST(ExpressionTest, DetectsPowerDomainErrorsAndOverflow) {
  for (const std::string text : {"0^0", "0^(-1)", "(-2)^0.5", "10^1000"}) {
    SCOPED_TRACE(text);
    Expression expression(text);
    EXPECT_THROW(expression.evaluate(), std::invalid_argument);
  }
  Expression expression("(-2)^3 + 9^0.5");
  EXPECT_DOUBLE_EQ(expression.evaluate(), -5);
  expression.set_text("x*x");
  expression.set_variable("x", std::numeric_limits<double>::max());
  EXPECT_THROW(expression.evaluate(), std::invalid_argument);
}

TEST(ExpressionTest, DetectsTrigonometricPoles) {
  Expression expression("tg(x)");
  expression.set_variable("x", 3.14159265358979323846 / 2);
  EXPECT_THROW(expression.evaluate(), std::invalid_argument);
  expression.set_text("ctg(0)");
  EXPECT_THROW(expression.evaluate(), std::invalid_argument);
}

TEST(ExpressionTest, EmptyObjectCanBeInitializedAndEvaluatedRepeatedly) {
  Expression expression;
  EXPECT_THROW(expression.evaluate(), std::invalid_argument);
  expression.set_text("2 + 3");
  for (int i = 0; i < 10; ++i) EXPECT_DOUBLE_EQ(expression.evaluate(), 5);
}

TEST(ExpressionTest, CopiesKeepIndependentLexemsAndVariables) {
  Expression original("x + 1");
  original.set_variable("x", 2);
  Expression duplicate(original);
  duplicate.set_variable("x", 5);
  EXPECT_DOUBLE_EQ(original.evaluate(), 3);
  EXPECT_DOUBLE_EQ(duplicate.evaluate(), 6);
  Expression assigned;
  assigned = duplicate;
  duplicate.set_text("0");
  EXPECT_DOUBLE_EQ(assigned.evaluate(), 6);
  Expression moved(std::move(assigned));
  EXPECT_DOUBLE_EQ(moved.evaluate(), 6);
}

TEST(ExpressionTest, HandlesDeepParenthesesAndLongPostfix) {
  Expression expression(std::string(500, '(') + "1" + std::string(500, ')'));
  EXPECT_DOUBLE_EQ(expression.evaluate(), 1);
  std::string text = "1";
  for (int i = 0; i < 1000; ++i) text += "+1";
  expression.set_text(text);
  EXPECT_DOUBLE_EQ(expression.evaluate(), 1001);
}

TEST(SeriesTest, SineAndCosineMatchReferenceAcrossPeriods) {
  for (int i = -200; i <= 200; ++i) {
    double x = i / 7.0;
    SCOPED_TRACE(x);
    EXPECT_NEAR(series::sin(x), std::sin(x), 2e-14);
    EXPECT_NEAR(series::cos(x), std::cos(x), 2e-14);
  }
}

TEST(SeriesTest, TangentAndCotangentMatchReferenceAwayFromPoles) {
  for (double x : {-2.0, -0.5, 0.1, 0.5, 1.0, 2.0}) {
    SCOPED_TRACE(x);
    EXPECT_NEAR(series::tg(x), std::tan(x), 1e-12);
    EXPECT_NEAR(series::ctg(x), 1 / std::tan(x), 1e-12);
  }
}

TEST(SeriesTest, HandlesZeroSmallArgumentsAndSymmetry) {
  EXPECT_DOUBLE_EQ(series::sin(0), 0);
  EXPECT_DOUBLE_EQ(series::cos(0), 1);
  EXPECT_NEAR(series::sin(1e-10), 1e-10, 1e-25);
  EXPECT_NEAR(series::sin(-0.7), -series::sin(0.7), 1e-15);
  EXPECT_NEAR(series::cos(-0.7), series::cos(0.7), 1e-15);
  EXPECT_DOUBLE_EQ(series::abs(-3.5), 3.5);
  EXPECT_DOUBLE_EQ(series::abs(0), 0);
}

TEST(SeriesTest, RejectsNonFiniteArgumentsAndPoles) {
  EXPECT_THROW(series::sin(INFINITY), std::domain_error);
  EXPECT_THROW(series::cos(NAN), std::domain_error);
  EXPECT_THROW(series::tg(3.14159265358979323846 / 2), std::domain_error);
  EXPECT_THROW(series::ctg(0), std::domain_error);
}
