#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    int old_rank1, new_rank1;
    new_rank1 = 2*x - y;
    while (x > 0 && x > y) {
        old_rank1 = new_rank1;
        y = y + x;
        new_rank1 = 2*x - y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0 && x > y));
    }
    return 0;
}
