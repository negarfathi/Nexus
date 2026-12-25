#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int c;
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    c = 0;
    int old_rank1;
    int new_rank1 = x - (y + z);
    while (x > y + z) {
        old_rank1 = new_rank1;
        y = y + 1;
        z = z + 1;
        c = c + 1;
        new_rank1 = x - (y + z);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > y + z));
    }
    return 0;
}


