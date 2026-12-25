#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, oldx;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    int old_rank1;
    int new_rank1 = 16*x - 21*y;
    while (4*x - 5*y > 0) {
        old_rank1 = new_rank1;
        oldx = x;
        x = 2*oldx + 4*y;
        y = 4*oldx;
        new_rank1 = 16*x - 21*y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(4*x - 5*y > 0));
    }
    return 0;
}


