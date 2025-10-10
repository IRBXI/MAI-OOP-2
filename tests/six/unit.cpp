#include "six.hpp"
#include <gtest/gtest.h>

TEST(SixConstructorTest, DefaultConstructor) {
    lib::six::Six num;

    EXPECT_TRUE(lib::six::Six::Equals(num, num));
}

TEST(SixConstructorTest, CountConstructor) {
    lib::six::Six num1(2, 3); // "33" in base-6 = 3*6 + 3 = 21 decimal
    lib::six::Six num2(4, 5); // "5555" in base-6 = 5*216 + 5*36 + 5*6 + 5

    EXPECT_TRUE(lib::six::Six::Equals(num1, num1));
    EXPECT_TRUE(lib::six::Six::Equals(num2, num2));
}

TEST(SixConstructorTest, CountConstructorInvalidDigits) {
    EXPECT_THROW(lib::six::Six num(3, 6), std::invalid_argument);
    EXPECT_THROW(lib::six::Six num(2, 10), std::invalid_argument);
    EXPECT_THROW(lib::six::Six num(1, 255), std::invalid_argument);
}

TEST(SixConstructorTest, InitializerListConstructor) {
    lib::six::Six num1{1, 2, 3};
    lib::six::Six num2{5, 0, 1};
    lib::six::Six num3{0};
    EXPECT_TRUE(lib::six::Six::Equals(num1, num1));
    EXPECT_TRUE(lib::six::Six::Equals(num2, num2));
    EXPECT_TRUE(lib::six::Six::Equals(num3, num3));
}

TEST(SixConstructorTest, InitializerListInvalidDigits) {
    // Should throw for digits >= 6
    EXPECT_THROW(lib::six::Six({1, 6, 2}), std::invalid_argument);
    EXPECT_THROW(lib::six::Six({7}), std::invalid_argument);
    EXPECT_THROW(lib::six::Six({0, 1, 2, 3, 4, 5, 6}), std::invalid_argument);
}

TEST(SixConstructorTest, StringConstructor) {
    // Test valid base-6 strings
    std::string str1 = "123"; // "123" in base-6
    std::string str2 = "0";   // "0" in base-6
    std::string str3 = "5";   // "5" in base-6
    std::string str4 = "105"; // "105" in base-6
    EXPECT_NO_THROW(lib::six::Six num1(str1));
    EXPECT_NO_THROW(lib::six::Six num2(str2));
    EXPECT_NO_THROW(lib::six::Six num3(str3));
    EXPECT_NO_THROW(lib::six::Six num4(str4));
}

TEST(SixConstructorTest, StringConstructorInvalidCharacters) {
    // Should throw for non-base-6 digits
    std::string str1 = "16";   // '6' is invalid
    std::string str2 = "a12";  // 'a' is invalid
    std::string str3 = "12.3"; // '.' is invalid
    std::string str4 = "";     // empty string
    std::string str5 = "9";    // '9' is invalid

    EXPECT_THROW(lib::six::Six num1(str1), std::invalid_argument);
    EXPECT_THROW(lib::six::Six num2(str2), std::invalid_argument);
    EXPECT_THROW(lib::six::Six num3(str3), std::invalid_argument);
    EXPECT_THROW(lib::six::Six num4(str4), std::invalid_argument);
    EXPECT_THROW(lib::six::Six num5(str5), std::invalid_argument);
}

TEST(SixArithmeticTest, AddBasicOperations) {
    lib::six::Six zero{0};            // {0} = 0*1 = 0
    lib::six::Six one{1};             // {1} = 1*1 = 1
    lib::six::Six two{2};             // {2} = 2*1 = 2
    lib::six::Six six{0, 1};          // {0, 1} = 0*1 + 1*6 = 6
    lib::six::Six seven{1, 1};        // {1, 1} = 1*1 + 1*6 = 7
    lib::six::Six thirtySix{0, 0, 1}; // {0, 0, 1} = 0*1 + 0*6 + 1*36 = 36

    // 0 + 0 = 0
    lib::six::Six result1 = lib::six::Six::Add(zero, zero);
    EXPECT_TRUE(lib::six::Six::Equals(result1, zero));

    // 1 + 0 = 1
    lib::six::Six result2 = lib::six::Six::Add(one, zero);
    EXPECT_TRUE(lib::six::Six::Equals(result2, one));

    // 1 + 1 = 2
    lib::six::Six result3 = lib::six::Six::Add(one, one);
    EXPECT_TRUE(lib::six::Six::Equals(result3, two));

    // 1 + 6 = 7
    lib::six::Six result4 = lib::six::Six::Add(one, six);
    EXPECT_TRUE(lib::six::Six::Equals(result4, seven));
}

TEST(SixArithmeticTest, AddWithCarry) {
    lib::six::Six five{5};   // {5} = 5
    lib::six::Six one{1};    // {1} = 1
    lib::six::Six six{0, 1}; // {0, 1} = 6
    lib::six::Six ten{4, 1}; // {4, 1} = 4*1 + 1*6 = 10

    // 5 + 1 = 6
    lib::six::Six result1 = lib::six::Six::Add(five, one);
    EXPECT_TRUE(lib::six::Six::Equals(result1, six));

    // 5 + 5 = 10
    lib::six::Six result2 = lib::six::Six::Add(five, five);
    EXPECT_TRUE(lib::six::Six::Equals(result2, ten));

    // 7 + 8 = 15 = {3, 2} = 3*1 + 2*6 = 3 + 12 = 15
    lib::six::Six seven{1, 1};   // {1, 1} = 7
    lib::six::Six eight{2, 1};   // {2, 1} = 8
    lib::six::Six fifteen{3, 2}; // {3, 2} = 15
    lib::six::Six result3 = lib::six::Six::Add(seven, eight);
    EXPECT_TRUE(lib::six::Six::Equals(result3, fifteen));
}

TEST(SixArithmeticTest, AddDifferentLengths) {
    // Test adding numbers with different digit counts
    lib::six::Six small{5}; // {5} = 5
    lib::six::Six large{3, 2,
                        1}; // {3, 2, 1} = 3*1 + 2*6 + 1*36 = 3 + 12 + 36 = 51
    lib::six::Six expected{
        2, 3, 1}; // {2, 3, 1} = 2*1 + 3*6 + 1*36 = 2 + 18 + 36 = 56

    // 5 + 51 = 56
    lib::six::Six result = lib::six::Six::Add(small, large);
    EXPECT_TRUE(lib::six::Six::Equals(result, expected));
}

TEST(SixArithmeticTest, SubtractBasicOperations) {
    lib::six::Six zero{0};
    lib::six::Six one{1};
    lib::six::Six two{2};
    lib::six::Six three{3};
    lib::six::Six five{5};
    lib::six::Six six{0, 1};

    // 1 - 1 = 0
    lib::six::Six result1 = lib::six::Six::Subtract(one, one);
    EXPECT_TRUE(lib::six::Six::Equals(result1, zero));

    // 5 - 2 = 3
    lib::six::Six result2 = lib::six::Six::Subtract(five, two);
    EXPECT_TRUE(lib::six::Six::Equals(result2, three));

    // 6 - 1 = 5
    lib::six::Six result3 = lib::six::Six::Subtract(six, one);
    EXPECT_TRUE(lib::six::Six::Equals(result3, five));

    // 3 - 0 = 3
    lib::six::Six result4 = lib::six::Six::Subtract(three, zero);
    EXPECT_TRUE(lib::six::Six::Equals(result4, three));
}

TEST(SixArithmeticTest, SubtractWithBorrow) {
    // Test subtraction that requires borrowing
    lib::six::Six six{0, 1}; // {0, 1} = 6
    lib::six::Six one{1};    // {1} = 1
    lib::six::Six five{5};   // {5} = 5

    // 6 - 1 = 5
    lib::six::Six result1 = lib::six::Six::Subtract(six, one);
    EXPECT_TRUE(lib::six::Six::Equals(result1, five));

    // 10 - 1 = 9 = {3, 1} = 3*1 + 1*6 = 9
    lib::six::Six ten{4, 1};  // {4, 1} = 10
    lib::six::Six nine{3, 1}; // {3, 1} = 9
    lib::six::Six result2 = lib::six::Six::Subtract(ten, one);
    EXPECT_TRUE(lib::six::Six::Equals(result2, nine));

    // 12 - 5 = 7 = {1, 1} = 7
    lib::six::Six twelve{0, 2}; // {0, 2} = 12
    lib::six::Six seven{1, 1};  // {1, 1} = 7
    lib::six::Six result3 = lib::six::Six::Subtract(twelve, five);
    EXPECT_TRUE(lib::six::Six::Equals(result3, seven));
}

TEST(SixArithmeticTest, SubtractInvalidResults) {
    // Test subtraction that would give negative results
    lib::six::Six one{1};
    lib::six::Six two{2};
    lib::six::Six zero{0};

    // 1 - 2 should throw (negative result)
    EXPECT_THROW(lib::six::Six::Subtract(one, two), std::invalid_argument);

    // 0 - 1 should throw
    EXPECT_THROW(lib::six::Six::Subtract(zero, one), std::invalid_argument);

    // 5 - 6 should throw
    lib::six::Six five{5};
    lib::six::Six six{0, 1};
    EXPECT_THROW(lib::six::Six::Subtract(five, six), std::invalid_argument);
}

TEST(SixArithmeticTest, ComplexAddition) {
    // Test more complex addition scenarios
    // 25 + 17 = 42
    // 25 in base-6: 25/6=4 remainder 1, so {1, 4} = 1 + 4*6 = 25
    // 17 in base-6: 17/6=2 remainder 5, so {5, 2} = 5 + 2*6 = 17
    // 42 in base-6: 42/6=7 remainder 0, 7/6=1 remainder 1, so {0, 1, 1} = 0 +
    // 1*6 + 1*36 = 42

    lib::six::Six twentyFive{1, 4};  // {1, 4} = 25
    lib::six::Six seventeen{5, 2};   // {5, 2} = 17
    lib::six::Six fortyTwo{0, 1, 1}; // {0, 1, 1} = 42

    lib::six::Six result = lib::six::Six::Add(twentyFive, seventeen);
    EXPECT_TRUE(lib::six::Six::Equals(result, fortyTwo));
}

TEST(SixArithmeticTest, LargeNumberAddition) {
    // 100 + 200 = 300
    // 100 in base-6: 100/36=2 remainder 28, 28/6=4 remainder 4, so {4, 4, 2} =
    // 4 + 4*6 + 2*36 = 100 200 in base-6: 200/36=5 remainder 20, 20/6=3
    // remainder 2, so {2, 3, 5} = 2 + 3*6 + 5*36 = 200 300 in base-6: 300/36=8
    // remainder 12, 8/6=1 remainder 2, 12/6=2 remainder 0, so {0, 2, 2, 1} = 0
    // + 2*6 + 2*36 + 1*216 = 300

    lib::six::Six hundred{4, 4, 2};         // {4, 4, 2} = 100
    lib::six::Six twoHundred{2, 3, 5};      // {2, 3, 5} = 200
    lib::six::Six threeHundred{0, 2, 2, 1}; // {0, 2, 2, 1} = 300

    lib::six::Six result = lib::six::Six::Add(hundred, twoHundred);
    EXPECT_TRUE(lib::six::Six::Equals(result, threeHundred));
}

TEST(SixComparisonTest, LessThan) {
    lib::six::Six zero{0};
    lib::six::Six one{1};
    lib::six::Six two{2};
    lib::six::Six five{5};
    lib::six::Six six{0, 1};
    lib::six::Six seven{1, 1};

    EXPECT_TRUE(lib::six::Six::Less(zero, one));
    EXPECT_TRUE(lib::six::Six::Less(one, two));
    EXPECT_TRUE(lib::six::Six::Less(five, six));
    EXPECT_TRUE(lib::six::Six::Less(six, seven));
    EXPECT_FALSE(lib::six::Six::Less(one, zero));
    EXPECT_FALSE(lib::six::Six::Less(seven, six));
}

TEST(SixComparisonTest, LessThanDifferentLengths) {
    lib::six::Six small{5};       // {5} = 5
    lib::six::Six medium{0, 1};   // {0, 1} = 6
    lib::six::Six large{1, 0, 1}; // {1, 0, 1} = 1 + 0*6 + 1*36 = 37

    EXPECT_TRUE(lib::six::Six::Less(small, medium));
    EXPECT_TRUE(lib::six::Six::Less(medium, large));
    EXPECT_TRUE(lib::six::Six::Less(small, large));
}

TEST(SixComparisonTest, GreaterThan) {
    lib::six::Six zero{0};
    lib::six::Six one{1};
    lib::six::Six two{2};
    lib::six::Six five{5};
    lib::six::Six six{0, 1};
    lib::six::Six seven{1, 1};

    EXPECT_TRUE(lib::six::Six::Greater(one, zero));
    EXPECT_TRUE(lib::six::Six::Greater(two, one));
    EXPECT_TRUE(lib::six::Six::Greater(six, five));
    EXPECT_TRUE(lib::six::Six::Greater(seven, six));
    EXPECT_FALSE(lib::six::Six::Greater(zero, one));
    EXPECT_FALSE(lib::six::Six::Greater(five, six));
}

TEST(SixComplexTest, MultipleOperationsChain) {
    // Test chaining multiple operations
    // a = 8 = {2, 1} = 2 + 1*6 = 8
    // b = 14 = {2, 2} = 2 + 2*6 = 14
    // c = 5 = {5} = 5
    // (a + b) - c = (8 + 14) - 5 = 17
    // 17 in base-6 = {5, 2} = 5 + 2*6 = 17

    lib::six::Six a{2, 1}; // 8
    lib::six::Six b{2, 2}; // 14
    lib::six::Six c{5};    // 5

    lib::six::Six sum = lib::six::Six::Add(a, b);           // 8 + 14 = 22
    lib::six::Six result = lib::six::Six::Subtract(sum, c); // 22 - 5 = 17

    lib::six::Six expected{5, 2}; // 17
    EXPECT_TRUE(lib::six::Six::Equals(result, expected));
}

TEST(SixComplexTest, IdentityOperations) {
    lib::six::Six num{3, 2, 1}; // {3, 2, 1} = 3 + 2*6 + 1*36 = 51
    lib::six::Six zero{0};

    // n + 0 = n
    lib::six::Six result1 = lib::six::Six::Add(num, zero);
    EXPECT_TRUE(lib::six::Six::Equals(result1, num));

    // n - 0 = n
    lib::six::Six result2 = lib::six::Six::Subtract(num, zero);
    EXPECT_TRUE(lib::six::Six::Equals(result2, num));

    // n - n = 0
    lib::six::Six result3 = lib::six::Six::Subtract(num, num);
    EXPECT_TRUE(lib::six::Six::Equals(result3, zero));

    // copy(n) = n
    lib::six::Six result4 = lib::six::Six::Copy(num);
    EXPECT_TRUE(lib::six::Six::Equals(result4, num));
}
