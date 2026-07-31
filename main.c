#include "mm.h"

int main(void) {
    if (mm_init() != 0) {
        return 1;
    }
    return 0;
}

