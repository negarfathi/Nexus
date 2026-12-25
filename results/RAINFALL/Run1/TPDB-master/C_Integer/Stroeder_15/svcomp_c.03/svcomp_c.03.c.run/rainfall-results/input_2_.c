#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int c, x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    c = 0;
    int old_rank1, old_rank2;
    int new_rank1 = y - x;
    int new_rank2 = (y - z > 0) ? (y - z) : 0;
    while (x < y) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (x < z) {
            x = x + 1;
        } else {
            z = z + 1;
        }
        c = c + 1;
        new_rank1 = y - x;
        new_rank2 = (y - z > 0) ? (y - z) : 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x < y));
    }
    return 0;
}


