/* Standalone, single-threaded test. Run from kernel/:
   cc -ffreestanding -Iinclude -Iframework -I../abstract-machine/am/include \
      -I../abstract-machine/klib/include -DARCH_H='"arch/x86_64-qemu.h"' \
      src/common.c src/page.c tests/page_test.c -o /tmp/page_test
*/
#include <page.h>
#include <stdio.h>
#include <stdlib.h>

static _Alignas(PHSICS_UNIT) unsigned char arena[2 * PHSICS_UNIT];

/* Host replacements for the abstract machine primitives used by common.c. */
int atomic_xchg(int *addr, int value) {
    int old = *addr;
    *addr = value;
    return old;
}

void putch(char ch) {
    putchar(ch);
}

void halt(int code) {
    exit(code);
}

int main(void) {
    page_system_init(arena, arena + sizeof arena);
    void *whole = page_alloc(PHSICS_UNIT);
    assert(whole != NULL);
    assert(page_alloc(4096) == NULL);
    page_free(whole);

    void *small = page_alloc(4096);
    assert(small == whole);
    void *half = page_alloc(PHSICS_UNIT / 2);
    assert(half != NULL);
    void *other = page_alloc(4096);
    assert(other != NULL && other != small);

    page_free(small);
    page_free(other);
    page_free(half);
    assert(page_alloc(PHSICS_UNIT) == whole);
    return 0;
}
