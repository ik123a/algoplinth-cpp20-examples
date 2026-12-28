// Companion to: https://algoplinth.pages.dev/reference/cpp/cpp-unordered-map-vs-map/
// Compile: g++ -std=c++20 -Wall -Wextra -Wpedantic unordered_map_vs_map.cpp -o unordered_map_vs_map

#include <cstddef>
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <string_view>
#include <unordered_map>

struct Coord {
    int x = 0;
    int y = 0;
    bool operator==(const Coord& other) const noexcept = default;
};

struct CoordHash {
    std::size_t operator()(const Coord& c) const noexcept {
        const std::size_t h1 = std::hash<int>{}(c.x);
        const std::size_t h2 = std::hash<int>{}(c.y);
        return h1 ^ (h2 + 0x9e3779b9U + (h1 << 6U) + (h1 >> 2U));
    }
};

int main() {
    std::cout << "=== Trap: operator[] silently inserts missing keys ===\n";
    std::unordered_map<std::string, int> scores{{"alice", 92}, {"bob", 85}};
    std::cout << "Size before reading scores[\"charlie\"]: " << scores.size() << '\n';
    const int charlie = scores["charlie"]; // Inserts {"charlie", 0}!
    std::cout << "Read value: " << charlie << ", size after: " << scores.size() << '\n';

    std::cout << "\n=== Safe lookup: C++20 contains(), find(), and try_emplace() ===\n";
    std::cout << "contains(\"dana\"): " << std::boolalpha << scores.contains("dana")
              << " (size stays " << scores.size() << ")\n";
    if (const auto it = scores.find("alice"); it != scores.end()) {
        std::cout << "find(\"alice\") -> " << it->second << '\n';
    }
    const auto [it1, inserted1] = scores.try_emplace("alice", 100);
    const auto [it2, inserted2] = scores.try_emplace("dana", 97);
    std::cout << "try_emplace(\"alice\", 100): inserted=" << inserted1 << ", value=" << it1->second << '\n';
    std::cout << "try_emplace(\"dana\", 97):   inserted=" << inserted2 << ", value=" << it2->second << '\n';

    std::cout << "\n=== std::map: sorted order, range queries, heterogeneous lookup ===\n";
    std::map<std::string, int, std::less<>> ordered{{"delta", 4}, {"alpha", 1}, {"charlie", 3}, {"bravo", 2}};
    const std::string_view key = "bravo";
    std::cout << "contains(string_view(\"bravo\")): " << ordered.contains(key) << '\n';
    std::cout << "Range [\"bravo\", \"delta\"):\n";
    for (auto it = ordered.lower_bound("bravo"); it != ordered.lower_bound("delta"); ++it) {
        std::cout << "  " << it->first << " -> " << it->second << '\n';
    }

    std::cout << "\n=== Custom key hashing in std::unordered_map ===\n";
    std::unordered_map<Coord, std::string, CoordHash> grid;
    grid.try_emplace(Coord{3, 4}, "checkpoint");
    if (const auto it = grid.find(Coord{3, 4}); it != grid.end()) {
        std::cout << "grid[{3, 4}] = " << it->second << '\n';
    }
    return 0;
}
