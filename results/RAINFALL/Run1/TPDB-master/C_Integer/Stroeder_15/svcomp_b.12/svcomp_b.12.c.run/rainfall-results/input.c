#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int c;
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    c = 0;
    int old_rank1, old_rank2;
    int new_rank1 = (x > 0 ? 2 * x : 0) + (y > 0 ? 2 * y : 0);
    int new_rank2 = 0;
    while ((x > 0) || (y > 0)) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (x > 0) {
            x = x - 1;
        } else {
            if (y > 0) {
                y = y - 1;
            } else {
            }
        }
        c = c + 1;
        new_rank1 = (x > 0 ? 2 * x : 0) + (y > 0 ? 2 * y : 0);
        new_rank2 = 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > 0 || y > 0));
    }
    return 0;
}


