#include "array.hpp"
#include <cstring>
#include <stdexcept>
#include <string>

namespace {
inline bool is_number(char c) noexcept { return c >= '0' and c <= '9'; }
} // namespace

namespace lib::array {

Array::Array() {}

Array::Array(const std::size_t count, const unsigned char value) {
    Reserve(count);
    size_ = count;
    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = value;
    }
}

Array::Array(const std::initializer_list<unsigned char> &init) {
    for (unsigned char x : init) {
        PushBack(x);
    }
}

Array::Array(const std::string &init) {
    if (init.empty()) {
        throw std::invalid_argument("The string shouldn't be empty");
    }
    Reserve(init.size());
    for (std::size_t i = 0; i < init.size(); ++i) {
        if (!is_number(init[i])) {
            throw std::invalid_argument(
                "The string should only contain numbers 0-9");
        }
        PushBack(static_cast<unsigned char>(init[i] - '0'));
    }
}

Array::Array(const Array &other) {
    Reserve(other.capacity_);
    size_ = other.size_;
    for (std::size_t i = 0; i < other.size_; ++i) {
        data_[i] = other.data_[i];
    }
}

Array::Array(Array &&other) noexcept
    : capacity_(other.capacity_), size_(other.size_), data_(other.data_) {
    other.capacity_ = 0;
    other.size_ = 0;
    other.data_ = nullptr;
}

Array::~Array() noexcept { delete[] data_; }

unsigned char &Array::Front() const noexcept { return data_[0]; }

unsigned char &Array::Back() const noexcept { return data_[size_ - 1]; }

std::size_t Array::Size() const noexcept { return size_; }

std::size_t Array::Capacity() const noexcept { return capacity_; }

unsigned char *Array::Data() const noexcept { return data_; }

unsigned char &Array::At(std::size_t pos) const noexcept { return data_[pos]; }

bool Array::IsEmpty() const noexcept { return size_ == 0; };

void Array::PushBack(unsigned char val) {
    if (size_ == capacity_) {
        Reserve(capacity_ * 2);
    }
    data_[size_] = val;
    size_++;
};

void Array::PopBack() noexcept { size_--; }

void Array::Reserve(std::size_t new_cap) {
    if (new_cap > capacity_ or capacity_ == 0) {
        std::size_t alloc_cap = std::max(new_cap, INITIAL_CAPACITY);
        unsigned char *new_data = new unsigned char[alloc_cap];
        if (data_) {
            std::memcpy(new_data, data_, size_);
            delete[] data_;
        }
        data_ = new_data;
        capacity_ = alloc_cap;
    }
}

void Array::Clear() noexcept { size_ = 0; }

void Array::Resize(size_t count, unsigned char value) {
    std::size_t old_size = size_;
    if (count < size_) {
        for (std::size_t i = 0; i < old_size - count; ++i) {
            PopBack();
        }
        return;
    }
    if (count > capacity_) {
        Reserve(count);
    }
    for (std::size_t i = 0; i < count - old_size; ++i) {
        PushBack(value);
    }
}

} // namespace lib::array
