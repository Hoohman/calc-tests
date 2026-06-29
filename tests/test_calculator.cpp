#include <gtest/gtest.h>

#include <stdexcept>
#include <tuple>

#include "Calculator.h"

TEST(CalculatorTest, AddPositiveNumber) {
  Calculator calc;
  EXPECT_EQ(calc.Add(10, 3), 13);
}

TEST(CalculatorTest, AddNegativeNumbers) {
  Calculator calc;
  EXPECT_EQ(calc.Add(-1, -100), -101);
}

TEST(CalculatorTest, SubtractPositiveNumbers) {
  Calculator calc;
  EXPECT_EQ(calc.Subtract(5, 3), 2);
}

TEST(CalculatorTest, MultiplyPositiveNumbers) {
  Calculator calc;
  EXPECT_EQ(calc.Multiply(2, 3), 6);
}

TEST(CalculatorTest, IsEvenWithEvenNumber) {
  Calculator calc;
  EXPECT_TRUE(calc.IsEven(4));
}

TEST(CalculatorTest, IsEvenWithOddNumber) {
  Calculator calc;
  EXPECT_FALSE(calc.IsEven(5));
}

TEST(CalculatorTest, DivideByZeroThrowsException) {
  Calculator calc;
  ASSERT_THROW(calc.Divide(10, 0), std::invalid_argument);
}

class CalculatorFixtureTest : public ::testing::Test {
protected:
  void SetUp() override {}
  Calculator calc;
};

TEST_F(CalculatorFixtureTest, AddWithFixture) {
  EXPECT_EQ(calc.Add(100, 150), 250);
}

TEST_F(CalculatorFixtureTest, SubtractWithFixture) {
  EXPECT_EQ(calc.Subtract(10, 4), 6);
}

class AddParamTest
    : public ::testing::TestWithParam<std::tuple<int, int, int>> {
protected:
  Calculator calc;
};

TEST_P(AddParamTest, CalculatesCorrectly) {
  auto [a, b, expected] = GetParam();
  EXPECT_EQ(calc.Add(a, b), expected);
}

INSTANTIATE_TEST_SUITE_P(AddTests, AddParamTest,
                         ::testing::Values(std::make_tuple(10, -5, 5),
                                           std::make_tuple(0, 0, 0),
                                           std::make_tuple(5, 0, 5)));

class SubtractParamTest
    : public ::testing::TestWithParam<std::tuple<int, int, int>> {
protected:
  Calculator calc;
};

TEST_P(SubtractParamTest, CalculatesCorrectly) {
  auto [a, b, expected] = GetParam();
  EXPECT_EQ(calc.Subtract(a, b), expected);
}

INSTANTIATE_TEST_SUITE_P(SubtractTests, SubtractParamTest,
                         ::testing::Values(std::make_tuple(3, 5, -2),
                                           std::make_tuple(-5, -3, -2)));

class MultiplyParamTest
    : public ::testing::TestWithParam<std::tuple<int, int, int>> {
protected:
  Calculator calc;
};

TEST_P(MultiplyParamTest, CalculatesCorrectly) {
  auto [a, b, expected] = GetParam();
  EXPECT_EQ(calc.Multiply(a, b), expected);
}

INSTANTIATE_TEST_SUITE_P(MultiplyTests, MultiplyParamTest,
                         ::testing::Values(std::make_tuple(10, 0, 0),
                                           std::make_tuple(-2, 3, -6),
                                           std::make_tuple(-4, -5, 20)));

class DivideParamTest
    : public ::testing::TestWithParam<std::tuple<int, int, double>> {
protected:
  Calculator calc;
};

TEST_P(DivideParamTest, CalculatesCorrectly) {
  auto [a, b, expected] = GetParam();
  EXPECT_DOUBLE_EQ(calc.Divide(a, b), expected);
}

INSTANTIATE_TEST_SUITE_P(DivideTests, DivideParamTest,
                         ::testing::Values(std::make_tuple(10, 2, 5.0),
                                           std::make_tuple(5, 2, 2.5),
                                           std::make_tuple(-10, 2, -5.0)));

class IsEvenParamTest : public ::testing::TestWithParam<std::tuple<int, bool>> {
protected:
  Calculator calc;
};

TEST_P(IsEvenParamTest, CalculatesCorrectly) {
  auto [input, expected] = GetParam();
  EXPECT_EQ(calc.IsEven(input), expected);
}

INSTANTIATE_TEST_SUITE_P(IsEvenTests, IsEvenParamTest,
                         ::testing::Values(std::make_tuple(0, true),
                                           std::make_tuple(-4, true),
                                           std::make_tuple(-5, false)));