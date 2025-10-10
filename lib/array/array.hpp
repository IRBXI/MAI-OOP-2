#pragma once
#include <initializer_list>
#include <string>

namespace lib::array {

const std::size_t INITIAL_CAPACITY = 10;

class Array {
  private:
    std::size_t capacity_ = 0;
    std::size_t size_ = 0;
    unsigned char *data_ = nullptr;

  public:
    Array();
    Array(const std::size_t count, const unsigned char value = 0);
    Array(const std::initializer_list<unsigned char> &init);
    Array(const std::string &init);
    Array(const Array &other);
    Array(Array &&other) noexcept;
    ~Array() noexcept;

    unsigned char &Front() const noexcept;
    unsigned char &Back() const noexcept;

    std::size_t Size() const noexcept;
    std::size_t Capacity() const noexcept;
    unsigned char *Data() const noexcept;

    // I wish I could use operator[] here
    unsigned char &At(std::size_t pos) const noexcept;

    bool IsEmpty() const noexcept;

    void PushBack(unsigned char val);
    void PopBack() noexcept;
    void Reserve(std::size_t new_cap);
    void Clear() noexcept;
    void Resize(std::size_t count, unsigned char value);
};

} // namespace lib::array
