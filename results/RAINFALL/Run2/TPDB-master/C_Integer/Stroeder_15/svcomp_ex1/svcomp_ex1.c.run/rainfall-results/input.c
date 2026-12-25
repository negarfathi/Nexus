#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, r;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    r = 1;
    int old_rank1, new_rank1 = y;
    while (y > 0) {
        old_rank1 = new_rank1;

        r = r*x;
        y = y - 1;
        new_rank1 = y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(y > 0));
    }
    return 0;
}
