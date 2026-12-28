// Companion to: https://algoplinth.pages.dev/learn/cpp/cpp-rule-of-zero-three-five/
// Compile: g++ -std=c++20 -Wall -Wextra -Wpedantic rule_of_five.cpp -o rule_of_five

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <type_traits>
#include <utility>
#include <vector>

// Trap (illustrated safely without triggering double-free UB):
// If a class owns a raw pointer and relies on the compiler-generated copy
// constructor/assignment, both objects store the exact same address:
//
//   struct BadBuffer {
//       int* data;
//       explicit BadBuffer(std::size_t n) : data(new int[n]{}) {}
//       ~BadBuffer() { delete[] data; } // Double-free when copied!
//   };

// Safe Rule of Five: defines or deletes all five special member functions.
class RuleOfFiveBuffer {
public:
    explicit RuleOfFiveBuffer(std::size_t count, int fill = 0)
        : size_(count), data_(count > 0 ? new int[count] : nullptr) {
        std::fill_n(data_, size_, fill);
        std::cout << "  [ctor]       size=" << size_ << " addr=" << static_cast<const void*>(data_) << '\n';
    }

    ~RuleOfFiveBuffer() {
        std::cout << "  [dtor]       size=" << size_ << " addr=" << static_cast<const void*>(data_) << '\n';
        delete[] data_;
    }

    RuleOfFiveBuffer(const RuleOfFiveBuffer& other)
        : size_(other.size_), data_(other.size_ > 0 ? new int[other.size_] : nullptr) {
        std::copy_n(other.data_, size_, data_);
        std::cout << "  [copy ctor]  size=" << size_ << " addr=" << static_cast<const void*>(data_) << '\n';
    }

    RuleOfFiveBuffer& operator=(const RuleOfFiveBuffer& other) {
        if (this == &other) {
            std::cout << "  [copy assign] self-assignment ignored\n";
            return *this;
        }
        int* new_data = other.size_ > 0 ? new int[other.size_] : nullptr;
        std::copy_n(other.data_, other.size_, new_data);
        delete[] data_;
        data_ = new_data;
        size_ = other.size_;
        std::cout << "  [copy assign] size=" << size_ << " addr=" << static_cast<const void*>(data_) << '\n';
        return *this;
    }

    RuleOfFiveBuffer(RuleOfFiveBuffer&& other) noexcept
        : size_(std::exchange(other.size_, 0)), data_(std::exchange(other.data_, nullptr)) {
        std::cout << "  [move ctor]  size=" << size_ << " addr=" << static_cast<const void*>(data_) << '\n';
    }

    RuleOfFiveBuffer& operator=(RuleOfFiveBuffer&& other) noexcept {
        if (this == &other) {
            std::cout << "  [move assign] self-move ignored\n";
            return *this;
        }
        delete[] data_;
        size_ = std::exchange(other.size_, 0);
        data_ = std::exchange(other.data_, nullptr);
        std::cout << "  [move assign] size=" << size_ << " addr=" << static_cast<const void*>(data_) << '\n';
        return *this;
    }

    std::size_t size() const noexcept { return size_; }
    const int* data() const noexcept { return data_; }

private:
    std::size_t size_ = 0;
    int* data_ = nullptr;
};

// Preferred Rule of Zero: delegate ownership to standard RAII members.
struct RuleOfZeroBuffer {
    std::vector<int> values;
};

static_assert(std::is_nothrow_move_constructible_v<RuleOfFiveBuffer>);
static_assert(std::is_nothrow_move_assignable_v<RuleOfFiveBuffer>);
static_assert(std::is_nothrow_move_constructible_v<RuleOfZeroBuffer>);

int main() {
    std::cout << "=== Rule of Five: deep copy, noexcept move, self-assign guard ===\n";
    {
        RuleOfFiveBuffer original(4, 7);
        RuleOfFiveBuffer deep_copy(original);
        std::cout << "Distinct heap buffers? " << (original.data() != deep_copy.data() ? "YES" : "NO") << '\n';

        RuleOfFiveBuffer& alias = deep_copy;
        deep_copy = alias; // Safe self-assignment test without -Wself-assign-overloaded.

        RuleOfFiveBuffer moved(std::move(original));
        std::cout << "Moved-from buffer is empty/null? "
                  << (original.size() == 0 && original.data() == nullptr ? "YES" : "NO") << '\n';
        RuleOfFiveBuffer assigned(1, 0);
        assigned = std::move(moved);
    }

    std::cout << "\n=== Rule of Zero: std::vector handles all five special members ===\n";
    RuleOfZeroBuffer a{{1, 2, 3, 4}};
    RuleOfZeroBuffer b = a;
    RuleOfZeroBuffer c = std::move(a);
    std::cout << "b.values.data() != c.values.data()? "
              << (b.values.data() != c.values.data() ? "YES" : "NO")
              << ", c.values.size() = " << c.values.size() << '\n';
    return 0;
}
