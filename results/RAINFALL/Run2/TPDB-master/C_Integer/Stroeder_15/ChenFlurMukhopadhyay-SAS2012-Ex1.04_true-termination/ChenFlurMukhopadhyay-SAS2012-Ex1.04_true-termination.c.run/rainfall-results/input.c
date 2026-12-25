#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, oldx;
    x = __VERIFIER_nondet_int();
    int old_rank1, new_rank1;
    oldx = 2 * x;
    new_rank1 = oldx;
    while (x > 1 && 2*x <= oldx) {
        old_rank1 = new_rank1;
        oldx = x;
        x = __VERIFIER_nondet_int();
        new_rank1 = oldx;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 1 && 2*x <= oldx));
    }
    return 0;
}
