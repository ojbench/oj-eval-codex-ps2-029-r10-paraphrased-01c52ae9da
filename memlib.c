#define _POSIX_C_SOURCE 200809L

#include "memlib.h"

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

static void *mem_start_brk = NULL;
static void *mem_brk = NULL;
static void *mem_max_addr = NULL;

void mem_init(void) {
    const size_t max_heap = 1ULL << 30;
    void *region = mmap(NULL, max_heap, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (region == MAP_FAILED) {
        perror("mmap");
        _exit(1);
    }

    mem_start_brk = region;
    mem_brk = region;
    mem_max_addr = (char *)region + max_heap;
}

void mem_reset(void) {
    if (mem_start_brk != NULL) {
        mem_brk = mem_start_brk;
    }
}

void *mem_sbrk(int incr) {
    if (mem_start_brk == NULL) {
        mem_init();
    }

    if (incr < 0 || (char *)mem_brk + incr > (char *)mem_max_addr) {
        errno = ENOMEM;
        return (void *)-1;
    }

    void *old_brk = mem_brk;
    mem_brk = (char *)mem_brk + incr;
    return old_brk;
}

void *mem_heap_lo(void) {
    return mem_start_brk;
}

void *mem_heap_hi(void) {
    return (char *)mem_brk - 1;
}

size_t mem_heapsize(void) {
    return (size_t)((char *)mem_brk - (char *)mem_start_brk);
}

size_t mem_pagesize(void) {
    long pagesize = sysconf(_SC_PAGESIZE);
    return pagesize > 0 ? (size_t)pagesize : 4096;
}
