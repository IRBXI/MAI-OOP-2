#include "six.hpp"
#include <stdexcept>
#include <string>

namespace {
inline bool is_valid_number(const char c) noexcept {
    return c >= '0' and c <= '5';
}

void RemoveLeadingZeros(lib::array::Array &arr) noexcept {
    while (arr.Size() > 1 and arr.Back() == 0) {
        arr.PopBack();
    }
}

} // namespace

namespace lib::six {

Six::Six() : digits_({0}) {}

Six::Six(const std::size_t count, const unsigned char value)
    : digits_(count, value) {
    if (value >= 6) {
        throw std::invalid_argument("The value should be a number 0-5");
    }
    if (value == 0 and count != 1) {
        throw std::invalid_argument("The value shouldn't have leading zeros");
    }
}

// We assume that that the number is given in the "big-endian" format
// So the least significant digit is given first
Six::Six(const std::initializer_list<unsigned char> &init) : digits_(init) {
    for (const unsigned char c : init) {
        if (c >= 6) {
            throw std::invalid_argument("All digits should be numbers 0-5");
        }
    }
}

// We assume that that the number is given in the "big-endian" format
// So the least significant digit is given first
Six::Six(std::string &init) : digits_(init) {
    for (const char c : init) {
        if (!is_valid_number(c)) {
            throw std::invalid_argument("All digits should be numbers 0-5");
        }
    }
}

// We don't validate here because it's a private constructor and we know the
// data will be valid
Six::Six(array::Array &&arr) noexcept : digits_(std::move(arr)) {}

Six Six::Add(const Six &a, const Six &b) noexcept {
    array::Array res_digits;
    res_digits.Reserve(std::max(a.digits_.Size(), b.digits_.Size()) + 1);
    std::size_t i = 0;
    unsigned char sum = 0;
    unsigned char carry = 0;
    while (i < a.digits_.Size() or i < b.digits_.Size() or carry != 0) {
        sum = carry;
        if (i < a.digits_.Size()) {
            sum += a.digits_.At(i);
        }
        if (i < b.digits_.Size()) {
            sum += b.digits_.At(i);
        }
        carry = sum / 6;
        sum %= 6;
        res_digits.PushBack(sum);
        i++;
    }
    RemoveLeadingZeros(res_digits);
    return Six{std::move(res_digits)};
}

Six Six::Subtract(const Six &a, const Six &b) {
    if (Six::Less(a, b)) {
        throw std::invalid_argument(
            "First argument should be greater or equal to the second one");
    }
    array::Array res_digits;
    res_digits.Reserve(std::max(a.digits_.Size(), b.digits_.Size()) + 1);
    std::size_t i = 0;
    char sum = 0;
    char carry = 0;
    while (i < a.digits_.Size() or i < b.digits_.Size() or carry != 0) {
        sum = carry;
        if (i < a.digits_.Size()) {
            sum += a.digits_.At(i);
        }
        if (i < b.digits_.Size()) {
            sum -= b.digits_.At(i);
        }
        if (sum < 0) {
            carry = -1;
            sum += 6;
        } else {
            carry = 0;
        }
        res_digits.PushBack(sum);
        i++;
    }
    RemoveLeadingZeros(res_digits);
    return Six{std::move(res_digits)};
}

Six Six::Copy(const Six &a) noexcept { return Six(a); }

bool Six::Equals(const Six &a, const Six &b) noexcept {
    if (a.digits_.Size() != b.digits_.Size()) {
        return false;
    }
    for (std::size_t i = 0; i < a.digits_.Size(); ++i) {
        if (a.digits_.At(i) != b.digits_.At(i)) {
            return false;
        }
    }
    return true;
}

bool Six::Less(const Six &a, const Six &b) noexcept {
    if (a.digits_.Size() < b.digits_.Size()) {
        return true;
    }
    if (a.digits_.Size() > b.digits_.Size()) {
        return false;
    }
    for (std::size_t i = 0; i < a.digits_.Size(); ++i) {
        if (a.digits_.At(i) == b.digits_.At(i)) {
            continue;
        }
        if (a.digits_.At(i) > b.digits_.At(i)) {
            return false;
        }
        if (a.digits_.At(i) < b.digits_.At(i)) {
            return true;
        }
    }
    return false;
}

bool Six::Greater(const Six &a, const Six &b) noexcept {
    return !Six::Equals(a, b) and !Six::Less(a, b);
}

} // namespace lib::six
