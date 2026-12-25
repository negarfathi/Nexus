#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int c;
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    c = 0;
    int old_rank1, old_rank2;
    int new_rank1 = x - y;
    int new_rank2 = 0;
    while (x > y) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        x = x - 1;
        y = y + 1;
        c = c + 1;
        new_rank1 = x - y;
        new_rank2 = 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(x > y));
    }
    return 0;
}


