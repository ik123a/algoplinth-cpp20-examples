# AlgoPlinth C17 / C++20 / C++23 Examples

Standalone, runnable companion examples for [AlgoPlinth](https://algoplinth.pages.dev/) guides covering classic C and C++ memory traps, ownership patterns, standard containers, and C++23 error handling.

Every program in `src/` compiles cleanly with `-Wall -Wextra -Wpedantic` under both **GCC** and **Clang**, avoids executing undefined behavior at runtime (traps are illustrated safely via address inspection, type checks, or commented snippets), passes **AddressSanitizer + UndefinedBehaviorSanitizer**, and exits with status `0`.

Interactive step-by-step companion: [C++ Exam & Memory Trap Lab](https://algoplinth.pages.dev/visualizers/cpp-traps/).

## Examples

| Program | Standard | What it demonstrates | AlgoPlinth Guide |
| --- | --- | --- | --- |
| [`src/vector_invalidation.cpp`](src/vector_invalidation.cpp) | C++20 | `push_back` buffer reallocation address change (trap) vs `reserve()`, index storage, and `std::erase_if` / updated `erase()` iterator | [std::vector Complete Reference](https://algoplinth.pages.dev/reference/cpp/cpp-vector-reference/) |
| [`src/vector_bool_proxy.cpp`](src/vector_bool_proxy.cpp) | C++20 | `std::vector<bool>` bit-packed proxy trap with `auto` vs explicit `bool`, `std::vector<std::uint8_t>`, and `std::reference_wrapper` | [std::vector\<bool\> Proxy & std::reference_wrapper Traps](https://algoplinth.pages.dev/reference/cpp/cpp-vector-bool-and-ref-wrapper/) |
| [`src/expected_vs_exceptions.cpp`](src/expected_vs_exceptions.cpp) | C++23 | Explicit recoverable errors with `std::expected<T, E>`, `std::unexpected`, and monadic `.and_then` / `.transform` / `.or_else` vs exceptions | [C++23 std::expected Reference](https://algoplinth.pages.dev/reference/cpp/cpp-expected-reference-cpp23/) |
| [`src/rule_of_five.cpp`](src/rule_of_five.cpp) | C++20 | Deep copy vs `noexcept` move and self-assignment guards in Rule of Five vs RAII Rule of Zero (`std::vector`) | [Rule of Zero, Three, and Five](https://algoplinth.pages.dev/learn/cpp/cpp-rule-of-zero-three-five/) |
| [`src/diamond_virtual_inheritance.cpp`](src/diamond_virtual_inheritance.cpp) | C++20 | Duplicate base subobjects in non-virtual diamond inheritance vs `virtual public` base sharing, most-derived initialization, and composition | [Virtual Inheritance and the Diamond Problem](https://algoplinth.pages.dev/learn/cpp/cpp-virtual-inheritance-diamond/) |
| [`src/dangling_string_view.cpp`](src/dangling_string_view.cpp) | C++20 | `std::string_view` lifetime and non-null-termination traps (shown safely without UB) vs returning `std::string` and using `std::span` | [std::string_view and std::span in C++20](https://algoplinth.pages.dev/learn/cpp/cpp-string-view-and-span/) |
| [`src/unordered_map_vs_map.cpp`](src/unordered_map_vs_map.cpp) | C++20 | `operator[]` accidental insertion trap vs `contains()`, `find()`, `try_emplace()`, sorted range bounds, custom hash, and heterogeneous lookup | [std::unordered_map vs std::map Reference](https://algoplinth.pages.dev/reference/cpp/cpp-unordered-map-vs-map/) |
| [`src/object_slicing.cpp`](src/object_slicing.cpp) | C++20 | By-value base parameter and container slicing trap vs `const Shape&`, `std::vector<std::unique_ptr<Shape>>`, and `std::variant` | [C++ Exam & Memory Trap Lab](https://algoplinth.pages.dev/visualizers/cpp-traps/) |
| [`src/c_realloc_trap.c`](src/c_realloc_trap.c) | C17 | `realloc` overwrite-on-failure leak trap vs temporary pointer rollback, overflow check, and typed pointer arithmetic scaling | [Pointer Arithmetic and realloc in C](https://algoplinth.pages.dev/learn/c/c-pointer-arithmetic-and-realloc/) |
| [`src/c_struct_padding.c`](src/c_struct_padding.c) | C17 | CPU alignment padding measured with `offsetof()` and `_Alignof()` vs descending-alignment field ordering for smaller arrays | [Struct Padding, Alignment, and Memory Layout in C](https://algoplinth.pages.dev/learn/c/c-struct-padding-alignment/) |

## Build and Run

Requires GCC 13+ or Clang 17+ (with libstdc++ 13+ or libc++ 17+ for C++23 `<expected>`).

```bash
mkdir -p build

# C17 examples
gcc -std=c17 -Wall -Wextra -Wpedantic -O2 -fsanitize=address,undefined src/c_realloc_trap.c -o build/c_realloc_trap
gcc -std=c17 -Wall -Wextra -Wpedantic -O2 -fsanitize=address,undefined src/c_struct_padding.c -o build/c_struct_padding

# C++20 examples
for f in vector_invalidation vector_bool_proxy rule_of_five diamond_virtual_inheritance dangling_string_view unordered_map_vs_map object_slicing; do
  g++ -std=c++20 -Wall -Wextra -Wpedantic -O2 -fsanitize=address,undefined "src/${f}.cpp" -o "build/${f}"
  "./build/${f}"
done

# C++23 example
g++ -std=c++23 -Wall -Wextra -Wpedantic -O2 -fsanitize=address,undefined src/expected_vs_exceptions.cpp -o build/expected_vs_exceptions
./build/expected_vs_exceptions
```

Swap `gcc`/`g++` with `clang`/`clang++` to verify under Clang (on Clang 18 with GCC 14 libstdc++, pass `-stdlib=libc++` for C++23 `<expected>` or use Clang 19+).

## Continuous Integration

GitHub Actions (`.github/workflows/ci.yml`) builds and runs all 10 programs across a Linux **GCC + Clang** matrix with `-Wall -Wextra -Wpedantic -Werror`, both in standard release mode and under **AddressSanitizer + UndefinedBehaviorSanitizer**.

## Related Resources

- [AlgoPlinth Home](https://algoplinth.pages.dev/)
- [C++ Iterator Invalidation Error Guide](https://algoplinth.pages.dev/errors/cpp-iterator-invalidation/)
- [C++ Exam & Memory Trap Lab](https://algoplinth.pages.dev/visualizers/cpp-traps/)

## License

MIT — see [LICENSE](LICENSE).
