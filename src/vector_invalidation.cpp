// Companion to: https://algoplinth.pages.dev/reference/cpp/cpp-vector-reference/
// Compile: g++ -std=c++20 -Wall -Wextra -Wpedantic vector_invalidation.cpp -o vector_invalidation

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::cout << "=== Trap: push_back reallocation invalidates iterators/pointers ===\n";
    std::vector<int> values{10, 20, 30};
    values.shrink_to_fit();

    // Record the buffer address as an integer so we never read an invalidated
    // pointer value after reallocation (dereferencing or even reading a stale
    // pointer value is UB).
    const std::uintptr_t old_addr = reinterpret_cast<std::uintptr_t>(values.data());
    const std::size_t old_cap = values.capacity();
    const std::size_t saved_index = 1; // Safe handle across reallocations.

    // Force at least one reallocation without hardcoding a growth factor.
    int next = 40;
    while (values.capacity() == old_cap) {
        values.push_back(next);
        next += 10;
    }

    const std::uintptr_t new_addr = reinterpret_cast<std::uintptr_t>(values.data());
    std::cout << "Old capacity: " << old_cap << ", new capacity: " << values.capacity() << '\n';
    std::cout << "Old buffer:   0x" << std::hex << old_addr << '\n';
    std::cout << "New buffer:   0x" << new_addr << std::dec << '\n';
    std::cout << "Buffer moved: " << (old_addr != new_addr ? "YES (old pointers/iterators are now dangling!)" : "NO")
              << '\n';

    // Safe lookup using the saved index instead of a saved pointer/iterator.
    std::cout << "Safe re-index values[" << saved_index << "] = " << values[saved_index] << '\n';

    std::cout << "\n=== Safe pattern 1: reserve() prevents reallocation within capacity ===\n";
    std::vector<int> reserved;
    reserved.reserve(16);
    reserved.push_back(100);
    const int* pinned = &reserved[0];
    const std::uintptr_t before_reserve_push = reinterpret_cast<std::uintptr_t>(reserved.data());

    for (int i = 1; i < 16; ++i) {
        reserved.push_back(100 + i);
    }

    const std::uintptr_t after_reserve_push = reinterpret_cast<std::uintptr_t>(reserved.data());
    std::cout << "Buffer moved while within reserve(16): "
              << (before_reserve_push != after_reserve_push ? "YES" : "NO") << '\n';
    std::cout << "Pinned pointer still valid: *pinned = " << *pinned << '\n';

    std::cout << "\n=== Safe pattern 2: erase() return value & C++20 std::erase_if ===\n";
    std::vector<int> nums{1, 2, 3, 4, 5, 6};
    for (auto it = nums.begin(); it != nums.end(); ) {
        if (*it == 3) {
            it = nums.erase(it); // Reassign; never increment a stale iterator.
        } else {
            ++it;
        }
    }
    const std::size_t removed = std::erase_if(nums, [](int x) { return x % 2 == 0; });
    std::cout << "Removed by std::erase_if: " << removed << ", remaining:";
    for (int x : nums) {
        std::cout << ' ' << x;
    }
    std::cout << '\n';
    return 0;
}
