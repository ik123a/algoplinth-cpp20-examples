// Companion to: https://algoplinth.pages.dev/reference/cpp/cpp-expected-reference-cpp23/
// Compile: g++ -std=c++23 -Wall -Wextra -Wpedantic expected_vs_exceptions.cpp -o expected_vs_exceptions

#include <charconv>
#include <exception>
#include <expected>
#include <iostream>
#include <string>
#include <string_view>
#include <system_error>

enum class ParseError {
    Empty,
    InvalidSyntax,
    OutOfRange,
};

constexpr std::string_view describe(ParseError err) noexcept {
    switch (err) {
    case ParseError::Empty:
        return "input is empty";
    case ParseError::InvalidSyntax:
        return "contains non-digit characters";
    case ParseError::OutOfRange:
        return "port must be between 1 and 65535";
    }
    return "unknown error";
}

// Modern C++23: recoverable failure is explicit in the return type.
std::expected<int, ParseError> parse_port_expected(std::string_view text) noexcept {
    if (text.empty()) {
        return std::unexpected(ParseError::Empty);
    }

    int value = 0;
    const char* begin = text.data();
    const char* end = text.data() + text.size();
    const auto [ptr, ec] = std::from_chars(begin, end, value);

    if (ec == std::errc::result_out_of_range) {
        return std::unexpected(ParseError::OutOfRange);
    }
    if (ec != std::errc{} || ptr != end) {
        return std::unexpected(ParseError::InvalidSyntax);
    }
    if (value < 1 || value > 65535) {
        return std::unexpected(ParseError::OutOfRange);
    }
    return value;
}

// Traditional exception-based counterpart (caller cannot see failure mode in signature).
struct PortParseException final : std::exception {
    ParseError code;
    explicit PortParseException(ParseError err) noexcept : code(err) {}
    const char* what() const noexcept override { return describe(code).data(); }
};

int parse_port_throwing(std::string_view text) {
    const auto res = parse_port_expected(text);
    if (!res) {
        throw PortParseException(res.error());
    }
    return *res;
}

std::expected<int, ParseError> reject_privileged(int port) noexcept {
    if (port < 1024) {
        return std::unexpected(ParseError::OutOfRange);
    }
    return port;
}

int main() {
    constexpr std::string_view inputs[] = {"8080", "80", "abc", "", "70000"};

    std::cout << "=== C++23 std::expected (explicit, noexcept, monadic) ===\n";
    for (const std::string_view input : inputs) {
        const auto res = parse_port_expected(input);
        if (res) {
            std::cout << "  \"" << input << "\" -> port " << *res << '\n';
        } else {
            std::cout << "  \"" << input << "\" -> error: " << describe(res.error()) << '\n';
        }
    }

    std::cout << "\n=== Monadic pipeline (.and_then / .transform / .or_else) ===\n";
    for (const std::string_view input : {"8080", "80", "bad"}) {
        const auto summary =
            parse_port_expected(input)
                .and_then(reject_privileged)
                .transform([](int port) { return "accepted unprivileged port " + std::to_string(port); })
                .or_else([](ParseError err) -> std::expected<std::string, ParseError> {
                    return "fallback to 8080 (" + std::string(describe(err)) + ")";
                });
        std::cout << "  \"" << input << "\" -> " << *summary << '\n';
    }

    std::cout << "\n=== Exception counterpart (requires try/catch) ===\n";
    for (const std::string_view input : {"443", "abc"}) {
        try {
            const int port = parse_port_throwing(input);
            std::cout << "  \"" << input << "\" -> port " << port << '\n';
        } catch (const std::exception& ex) {
            std::cout << "  \"" << input << "\" -> caught: " << ex.what() << '\n';
        }
    }
    return 0;
}
