#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    int old_rank1;
    int new_rank1 = x - y;
    while (x > y && y >= 1 && y <= 2) {
        old_rank1 = new_rank1;
        x = x - y;
        y = __VERIFIER_nondet_int();
        new_rank1 = x - y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > y && y >= 1 && y <= 2));
    }
    return 0;
}


