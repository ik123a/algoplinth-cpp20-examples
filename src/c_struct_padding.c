/* Companion to: https://algoplinth.pages.dev/learn/c/c-struct-padding-alignment/ */
/* Compile: gcc -std=c17 -Wall -Wextra -Wpedantic c_struct_padding.c -o c_struct_padding */

#include <stddef.h>
#include <stdio.h>

/* Poor member ordering: internal padding after 'a' and 'c' plus tail padding. */
struct Padded {
    char a;
    double b;
    char c;
    int d;
};

/* Better member ordering: descending alignment minimizes inserted padding. */
struct Compact {
    double b;
    int d;
    char a;
    char c;
};

_Static_assert(sizeof(struct Compact) <= sizeof(struct Padded),
               "Reordering fields by descending alignment never increases struct size");

int main(void) {
    const size_t raw_fields = sizeof(char) + sizeof(double) + sizeof(char) + sizeof(int);
    const size_t padded_size = sizeof(struct Padded);
    const size_t compact_size = sizeof(struct Compact);

    printf("Sum of field sizes: %zu bytes\n\n", raw_fields);

    printf("=== struct Padded (align=%zu, sizeof=%zu, padding=%zu) ===\n",
           _Alignof(struct Padded), padded_size, padded_size - raw_fields);
    printf("  offsetof(a) = %zu (size %zu)\n", offsetof(struct Padded, a), sizeof(char));
    printf("  offsetof(b) = %zu (size %zu)\n", offsetof(struct Padded, b), sizeof(double));
    printf("  offsetof(c) = %zu (size %zu)\n", offsetof(struct Padded, c), sizeof(char));
    printf("  offsetof(d) = %zu (size %zu)\n", offsetof(struct Padded, d), sizeof(int));

    printf("\n=== struct Compact (align=%zu, sizeof=%zu, padding=%zu) ===\n",
           _Alignof(struct Compact), compact_size, compact_size - raw_fields);
    printf("  offsetof(b) = %zu (size %zu)\n", offsetof(struct Compact, b), sizeof(double));
    printf("  offsetof(d) = %zu (size %zu)\n", offsetof(struct Compact, d), sizeof(int));
    printf("  offsetof(a) = %zu (size %zu)\n", offsetof(struct Compact, a), sizeof(char));
    printf("  offsetof(c) = %zu (size %zu)\n", offsetof(struct Compact, c), sizeof(char));

    const size_t count = 1000000U;
    printf("\nFor %zu elements:\n", count);
    printf("  Padded  array: %zu bytes (%.2f MB)\n",
           padded_size * count, (double)(padded_size * count) / (1024.0 * 1024.0));
    printf("  Compact array: %zu bytes (%.2f MB)\n",
           compact_size * count, (double)(compact_size * count) / (1024.0 * 1024.0));
    printf("  Saved:         %zu bytes (%.2f MB)\n",
           (padded_size - compact_size) * count,
           (double)((padded_size - compact_size) * count) / (1024.0 * 1024.0));
    return 0;
}
