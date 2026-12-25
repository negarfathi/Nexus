#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    int old_rank1, new_rank1;
    new_rank1 = (y > z) ? (y - x) : (z - x);
    while (x < y) {
        old_rank1 = new_rank1;
        x = x + 1;
        y = z;
        new_rank1 = (y > z) ? (y - x) : (z - x);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x < y));
    }
    return 0;
}
