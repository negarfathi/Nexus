#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, tmp;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    tmp = __VERIFIER_nondet_int();
    int old_rank1;
    int new_rank1 = x - y;
    while (x > y) {
        old_rank1 = new_rank1;
        tmp = x;
        x = y;
        y = tmp;
        new_rank1 = x - y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > y));
    }
    return 0;
}


