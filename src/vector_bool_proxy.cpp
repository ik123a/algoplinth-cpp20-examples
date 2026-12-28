// Companion to: https://algoplinth.pages.dev/reference/cpp/cpp-vector-bool-and-ref-wrapper/
// Compile: g++ -std=c++20 -Wall -Wextra -Wpedantic vector_bool_proxy.cpp -o vector_bool_proxy

#include <cstdint>
#include <functional>
#include <iostream>
#include <type_traits>
#include <vector>

int main() {
    static_assert(!std::is_same_v<std::vector<bool>::reference, bool&>,
                  "std::vector<bool>::operator[] returns a proxy object, not bool&");
    static_assert(!std::is_lvalue_reference_v<std::vector<bool>::reference>);
    static_assert(std::is_same_v<std::vector<std::uint8_t>::reference, std::uint8_t&>);

    std::cout << "=== Trap: auto captures std::vector<bool>'s proxy object ===\n";
    std::vector<bool> flags{false, true, false};

    // Would NOT compile:
    //   bool& ref = flags[0];
    //   bool* ptr = &flags[0];
    auto proxy_copy = flags[0];     // Deduces proxy type, NOT bool!
    const bool value_copy = flags[0]; // Explicit bool snapshots the value.

    flags[0] = true; // Mutating the vector also changes what proxy_copy observes.
    std::cout << "After flags[0] = true:\n";
    std::cout << "  auto proxy_copy  -> " << std::boolalpha << static_cast<bool>(proxy_copy)
              << " (tracks the live bit!)\n";
    std::cout << "  bool value_copy  -> " << value_copy << " (independent snapshot)\n";

    std::cout << "\n=== Safe pattern 1: std::vector<std::uint8_t> for real addresses ===\n";
    std::vector<std::uint8_t> byte_flags{0, 1, 0};
    std::uint8_t& real_ref = byte_flags[0];
    std::uint8_t* real_ptr = &byte_flags[0];
    real_ref = 1;
    std::cout << "byte_flags[0] via real_ref: " << static_cast<int>(*real_ptr)
              << " (address " << static_cast<const void*>(real_ptr) << ")\n";

    std::cout << "\n=== Safe pattern 2: std::reference_wrapper in containers ===\n";
    int a = 10;
    int b = 20;
    // std::vector<int&> is ill-formed; store non-owning references with std::reference_wrapper.
    std::vector<std::reference_wrapper<int>> refs{std::ref(a), std::ref(b)};
    refs[0].get() = 42;
    std::cout << "After refs[0].get() = 42: a = " << a << ", b = " << b << '\n';
    return 0;
}
