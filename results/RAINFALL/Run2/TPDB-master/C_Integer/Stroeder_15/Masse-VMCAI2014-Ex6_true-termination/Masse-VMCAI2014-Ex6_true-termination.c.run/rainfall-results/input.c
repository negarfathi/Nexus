#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    int old_rank1;
    int new_rank1 = x + (y * (y + 3)) / 2 + 1;
    while (x >= 0) {
        old_rank1 = new_rank1;
        x = x + y;
        if (y >= 0) {
            y = y - 1;
        }
        new_rank1 = x + (y * (y + 3)) / 2 + 1;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0));
    }
    return 0;
}


