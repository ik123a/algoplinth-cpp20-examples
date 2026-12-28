/* Companion to: https://algoplinth.pages.dev/learn/c/c-pointer-arithmetic-and-realloc/ */
/* Compile: gcc -std=c17 -Wall -Wextra -Wpedantic c_realloc_trap.c -o c_realloc_trap */

#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * Trap (do NOT write this):
 *   buf = realloc(buf, new_cap * sizeof *buf);
 * If realloc fails and returns NULL, the only pointer to the original heap
 * buffer is overwritten and leaked.
 */

static int *safe_grow_ints(int *buf, size_t new_cap, int *ok) {
    if (ok != NULL) {
        *ok = 0;
    }
    if (new_cap > SIZE_MAX / sizeof *buf) {
        /* Reject integer overflow before multiplying. */
        return buf;
    }
    int *tmp = realloc(buf, new_cap * sizeof *buf);
    if (tmp == NULL) {
        /* Original buf remains valid and caller can still use or free it. */
        return buf;
    }
    if (ok != NULL) {
        *ok = 1;
    }
    return tmp;
}

int main(void) {
    printf("=== Pointer arithmetic scaling ===\n");
    int sample[4] = {10, 20, 30, 40};
    char bytes[4] = {'a', 'b', 'c', 'd'};
    const uintptr_t int_step = (uintptr_t)(&sample[1]) - (uintptr_t)(&sample[0]);
    const uintptr_t char_step = (uintptr_t)(&bytes[1]) - (uintptr_t)(&bytes[0]);
    printf("int*  + 1 advances %zu bytes (sizeof(int) = %zu)\n", (size_t)int_step, sizeof(int));
    printf("char* + 1 advances %zu byte  (sizeof(char) = %zu)\n", (size_t)char_step, sizeof(char));

    printf("\n=== Safe realloc growth ===\n");
    size_t cap = 4;
    int *buf = malloc(cap * sizeof *buf);
    if (buf == NULL) {
        return 1;
    }
    for (size_t i = 0; i < cap; ++i) {
        buf[i] = (int)(i + 1) * 10;
    }

    const uintptr_t old_addr = (uintptr_t)buf;
    int ok = 0;
    buf = safe_grow_ints(buf, 16, &ok);
    if (!ok) {
        free(buf);
        return 1;
    }
    cap = 16;
    const uintptr_t new_addr = (uintptr_t)buf;
    printf("Grew capacity 4 -> %zu (old=0x%" PRIxPTR ", new=0x%" PRIxPTR ", moved=%s)\n",
           cap, old_addr, new_addr, old_addr != new_addr ? "YES" : "NO");

    printf("\n=== Safe rollback on failed/overflowing growth ===\n");
    buf = safe_grow_ints(buf, SIZE_MAX, &ok);
    printf("Overflow growth succeeded? %s\n", ok ? "YES" : "NO (original buffer preserved!)");
    printf("Preserved values: %d %d %d %d\n", buf[0], buf[1], buf[2], buf[3]);

    free(buf);
    return 0;
}
