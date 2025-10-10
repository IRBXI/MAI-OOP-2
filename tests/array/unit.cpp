#include "array.hpp"
#include <gtest/gtest.h>

namespace tests::array {

class ArrayTestFixture : public ::testing::Test {
  protected:
    void SetUp() override {
        arr1.PushBack(1); // Numeric values, not chars
        arr1.PushBack(2);
        arr1.PushBack(3);

        full_array.PushBack(7);
        full_array.PushBack(8);
        full_array.PushBack(9);
    }

    lib::array::Array empty_array;
    lib::array::Array arr1;       // Contains numeric values 1, 2, 3
    lib::array::Array full_array; // Contains numeric values 7, 8, 9
};

TEST(ArrayConstructorTest, DefaultConstructor) {
    lib::array::Array arr;

    EXPECT_TRUE(arr.IsEmpty());
    EXPECT_EQ(arr.Size(), 0);
    EXPECT_GE(arr.Capacity(), 0);
    EXPECT_EQ(arr.Data(), nullptr);
}

TEST(ArrayConstructorTest, CountConstructor) {
    lib::array::Array arr(5, 'x');

    EXPECT_EQ(arr.Size(), 5);
    EXPECT_FALSE(arr.IsEmpty());

    for (std::size_t i = 0; i < 5; ++i) {
        EXPECT_EQ(arr.At(i), 'x');
    }
}

TEST(ArrayConstructorTest, InitializerListConstructor) {
    lib::array::Array arr{'a', 'b', 'c', 'd'};

    EXPECT_EQ(arr.Size(), 4);
    EXPECT_EQ(arr.At(0), 'a');
    EXPECT_EQ(arr.At(1), 'b');
    EXPECT_EQ(arr.At(2), 'c');
    EXPECT_EQ(arr.At(3), 'd');
}

TEST(ArrayConstructorTest, StringConstructor) {
    std::string str = "01234";
    lib::array::Array arr(str);

    EXPECT_EQ(arr.Size(), 5);
    EXPECT_EQ(arr.At(0), 0);
    EXPECT_EQ(arr.At(1), 1);
    EXPECT_EQ(arr.At(2), 2);
    EXPECT_EQ(arr.At(3), 3);
    EXPECT_EQ(arr.At(4), 4);
}

TEST(ArrayConstructorTest, CopyConstructor) {
    lib::array::Array original{'a', 'b', 'c'};
    lib::array::Array copy(original);

    EXPECT_EQ(copy.Size(), original.Size());
    EXPECT_EQ(copy.At(0), 'a');
    EXPECT_EQ(copy.At(1), 'b');
    EXPECT_EQ(copy.At(2), 'c');

    // Test deep copy
    copy.At(0) = 'x';
    EXPECT_EQ(original.At(0), 'a'); // Original should be unchanged
}

TEST(ArrayConstructorTest, MoveConstructor) {
    lib::array::Array original{'a', 'b', 'c'};
    lib::array::Array moved(std::move(original));

    EXPECT_EQ(moved.Size(), 3);
    EXPECT_EQ(moved.At(0), 'a');
    EXPECT_EQ(moved.At(1), 'b');
    EXPECT_EQ(moved.At(2), 'c');

    // Original should be in valid but unspecified state
    EXPECT_EQ(original.Size(), 0);
    EXPECT_EQ(original.Data(), nullptr);
}

TEST(ArrayConstructorTest, StringConstructorValidDigits) {
    // Test valid digit strings - should convert '0'-'9' to 0-9
    EXPECT_NO_THROW({
        lib::array::Array arr1("12345");
        EXPECT_EQ(arr1.Size(), 5);
        EXPECT_EQ(arr1.At(0), 1); // Numeric 1, not '1'
        EXPECT_EQ(arr1.At(1), 2);
        EXPECT_EQ(arr1.At(2), 3);
        EXPECT_EQ(arr1.At(3), 4);
        EXPECT_EQ(arr1.At(4), 5);
    });

    EXPECT_NO_THROW({
        lib::array::Array arr2("0");
        EXPECT_EQ(arr2.Size(), 1);
        EXPECT_EQ(arr2.At(0), 0); // Numeric 0
    });

    EXPECT_NO_THROW({
        lib::array::Array arr3("999999");
        EXPECT_EQ(arr3.Size(), 6);
        for (std::size_t i = 0; i < 6; ++i) {
            EXPECT_EQ(arr3.At(i), 9); // Numeric 9
        }
    });

    EXPECT_NO_THROW({
        lib::array::Array arr4("5");
        EXPECT_EQ(arr4.Size(), 1);
        EXPECT_EQ(arr4.At(0), 5);
    });
}

TEST(ArrayConstructorTest, StringConstructorInvalidCharacters) {
    // Test various invalid characters
    EXPECT_THROW(lib::array::Array arr("abc"), std::invalid_argument);
    EXPECT_THROW(lib::array::Array arr("12a45"), std::invalid_argument);
    EXPECT_THROW(lib::array::Array arr("1.23"), std::invalid_argument);
    EXPECT_THROW(lib::array::Array arr("12-45"), std::invalid_argument);
    EXPECT_THROW(lib::array::Array arr(""),
                 std::invalid_argument); // Empty string
    EXPECT_THROW(lib::array::Array arr("hello"), std::invalid_argument);
    EXPECT_THROW(lib::array::Array arr("123abc"), std::invalid_argument);
    EXPECT_THROW(lib::array::Array arr(" 123"), std::invalid_argument); // Space
    EXPECT_THROW(lib::array::Array arr("123 "),
                 std::invalid_argument); // Trailing space
    EXPECT_THROW(lib::array::Array arr("12\n34"),
                 std::invalid_argument); // Newline
    EXPECT_THROW(lib::array::Array arr("12\t34"), std::invalid_argument); // Tab
}

TEST(ArrayConstructorTest, StringConstructorBoundaryValues) {
    // Test strings with all possible valid digits
    EXPECT_NO_THROW({
        lib::array::Array arr("0123456789");
        EXPECT_EQ(arr.Size(), 10);
        for (std::size_t i = 0; i < 10; ++i) {
            EXPECT_EQ(arr.At(i), i); // Should contain 0,1,2,3,4,5,6,7,8,9
        }
    });
}

TEST_F(ArrayTestFixture, FrontAndBackOperations) {
    EXPECT_EQ(arr1.Front(), 1); // Numeric values
    EXPECT_EQ(arr1.Back(), 3);

    // Modify through references
    arr1.Front() = 8;
    arr1.Back() = 9;

    EXPECT_EQ(arr1.At(0), 8);
    EXPECT_EQ(arr1.At(2), 9);
}

TEST_F(ArrayTestFixture, PushBackWithReallocation) {
    for (std::size_t i = 0; i < 20; ++i) {
        empty_array.PushBack(i);
    }

    EXPECT_EQ(empty_array.Size(), 20);
    EXPECT_GE(empty_array.Capacity(), 20);

    for (std::size_t i = 0; i < 20; ++i) {
        EXPECT_EQ(empty_array.At(i), i);
    }
}

TEST_F(ArrayTestFixture, PopBackOperations) {
    EXPECT_EQ(arr1.Size(), 3);

    arr1.PopBack();
    EXPECT_EQ(arr1.Size(), 2);
    EXPECT_EQ(arr1.Back(), 2);

    arr1.PopBack();
    EXPECT_EQ(arr1.Size(), 1);
    EXPECT_EQ(arr1.Back(), 1);

    arr1.PopBack();
    EXPECT_EQ(arr1.Size(), 0);
    EXPECT_TRUE(arr1.IsEmpty());
}

TEST_F(ArrayTestFixture, AtMethodBounds) {
    // Test valid accesses
    EXPECT_EQ(arr1.At(0), 1);
    EXPECT_EQ(arr1.At(1), 2);
    EXPECT_EQ(arr1.At(2), 3);

    // Test modification through At()
    arr1.At(1) = 7;
    EXPECT_EQ(arr1.At(1), 7);
}

TEST_F(ArrayTestFixture, DataMethod) {
    unsigned char *data = arr1.Data();
    EXPECT_NE(data, nullptr);

    // Data should match array numeric contents
    EXPECT_EQ(data[0], 1);
    EXPECT_EQ(data[1], 2);
    EXPECT_EQ(data[2], 3);

    // Modification through data pointer should reflect in array
    data[1] = 5;
    EXPECT_EQ(arr1.At(1), 5);
}

} // namespace tests::array
