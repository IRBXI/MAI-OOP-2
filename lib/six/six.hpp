#pragma once
#include "array.hpp"

namespace lib::six {

class Six {
  private:
    const array::Array digits_;

  public:
    Six();
    Six(const std::size_t count, const unsigned char value = 0);
    Six(const std::initializer_list<unsigned char> &init);
    Six(std::string &init);

    static Six Add(const Six &a, const Six &b) noexcept;
    static Six Subtract(const Six &a, const Six &b);
    static Six Copy(const Six &a) noexcept;
    static bool Equals(const Six &a, const Six &b) noexcept;
    static bool Less(const Six &a, const Six &b) noexcept;
    static bool Greater(const Six &a, const Six &b) noexcept;

  private:
    Six(array::Array &&arr) noexcept;
};

} // namespace lib::six
