// Copyright 2026 ADS student project

#include "lib_expression/math_functions.h"

#include <cmath>
#include <stdexcept>

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kAccuracy = 1e-16;
constexpr double kPoleTolerance = 1e-12;

double reduce_angle(double x) {
  if (!std::isfinite(x)) {
    throw std::domain_error("The function argument must be finite");
  }
  return std::remainder(x, 2 * kPi);
}
}  // namespace

namespace series {
double abs(double x) { return x < 0 ? -x : x; }

double sin(double x) {
  x = reduce_angle(x);
  double term = x;
  double sum = term;
  for (int n = 1; n <= 30; ++n) {
    term *= -x * x / ((2 * n) * (2 * n + 1));
    sum += term;
    if (abs(term) < kAccuracy) {
      return sum;
    }
  }
  throw std::runtime_error("The sine series did not converge");
}

double cos(double x) {
  x = reduce_angle(x);
  double term = 1;
  double sum = term;
  for (int n = 1; n <= 30; ++n) {
    term *= -x * x / ((2 * n - 1) * (2 * n));
    sum += term;
    if (abs(term) < kAccuracy) {
      return sum;
    }
  }
  throw std::runtime_error("The cosine series did not converge");
}

double tg(double x) {
  double denominator = series::cos(x);
  if (abs(denominator) <= kPoleTolerance) {
    throw std::domain_error("tg is undefined or too close to a pole");
  }
  return series::sin(x) / denominator;
}

double ctg(double x) {
  double denominator = series::sin(x);
  if (abs(denominator) <= kPoleTolerance) {
    throw std::domain_error("ctg is undefined or too close to a pole");
  }
  return series::cos(x) / denominator;
}
}  // namespace series
