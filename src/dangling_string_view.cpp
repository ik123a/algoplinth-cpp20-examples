// Companion to: https://algoplinth.pages.dev/learn/cpp/cpp-string-view-and-span/
// Compile: g++ -std=c++20 -Wall -Wextra -Wpedantic dangling_string_view.cpp -o dangling_string_view

#include <cstdint>
#include <cstdio>
#include <iostream>
#include <span>
#include <string>
#include <string_view>
#include <vector>

// Trap 1 (never execute this version — return std::string instead!):
//   std::string_view make_dangling(std::string_view name) {
//       std::string temp = "Hello, " + std::string(name);
//       return temp; // DANGLING: temp is destroyed on return!
//   }

// Safe fix: return an owning std::string when creating new text.
std::string make_greeting(std::string_view name) {
    std::string out = "Hello, ";
    out.append(name);
    return out;
}

// Read-only parameter: std::string_view avoids copying literals and std::string.
int sum_values(std::span<const int> numbers) noexcept {
    int total = 0;
    for (int n : numbers) {
        total += n;
    }
    return total;
}

int main() {
    std::cout << "=== Trap 1 (safe): owning std::string prevents dangling return ===\n";
    const std::string greeting = make_greeting("AlgoPlinth");
    const std::string_view safe_view = greeting; // Valid while greeting stays alive and unchanged.
    std::cout << "safe_view: " << safe_view << '\n';

    std::cout << "\n=== Trap 2 (safe): string reallocation invalidates prior views ===\n";
    std::string owner = "short";
    const std::uintptr_t old_addr = reinterpret_cast<std::uintptr_t>(owner.data());
    const std::size_t old_cap = owner.capacity();

    // Grow past SSO/current capacity. Never dereference any string_view taken
    // before reallocation — comparing integer addresses detects the move safely.
    while (owner.capacity() == old_cap) {
        owner.append("0123456789abcdef");
    }
    const std::uintptr_t new_addr = reinterpret_cast<std::uintptr_t>(owner.data());
    std::cout << "Old buffer: 0x" << std::hex << old_addr << '\n';
    std::cout << "New buffer: 0x" << new_addr << std::dec << '\n';
    std::cout << "Prior string_view invalidated? " << (old_addr != new_addr ? "YES" : "NO") << '\n';

    std::cout << "\n=== Trap 3 (safe): sliced string_view is NOT null-terminated ===\n";
    const std::string full = "alpha,beta,gamma";
    const std::string_view slice = std::string_view(full).substr(0, 5); // "alpha", followed by ',' not '\0'.
    // Unsafe for C APIs: std::puts(slice.data()) would read past "alpha" to the end of full!
    // Safe: pass explicit length with %.*s, or materialize a std::string.
    std::printf("Length-bounded printf: %.*s (size=%zu)\n",
                static_cast<int>(slice.size()), slice.data(), slice.size());

    std::cout << "\n=== Companion: std::span<const int> for contiguous non-string slices ===\n";
    const int raw[] = {2, 4, 6};
    const std::vector<int> vec{10, 20, 30};
    std::cout << "sum(raw) = " << sum_values(raw) << ", sum(vec) = " << sum_values(vec) << '\n';
    return 0;
}
