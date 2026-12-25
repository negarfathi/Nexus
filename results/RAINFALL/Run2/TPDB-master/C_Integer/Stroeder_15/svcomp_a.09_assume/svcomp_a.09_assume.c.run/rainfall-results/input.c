#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    int old_rank1, new_rank1 = x - z;
    while (y > 0 && x >= z) {
        old_rank1 = new_rank1;
        z = z + y;
        new_rank1 = x - z;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(y > 0 && x >= z));
    }
    return 0;
}
