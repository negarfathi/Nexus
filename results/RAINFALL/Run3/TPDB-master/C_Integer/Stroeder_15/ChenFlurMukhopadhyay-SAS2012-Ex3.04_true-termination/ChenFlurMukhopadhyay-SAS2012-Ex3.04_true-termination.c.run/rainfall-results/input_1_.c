#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();

    int old_rank1, old_rank2;
    int new_rank1 = z - x;
    int new_rank2 = (y < 0) ? -y : (y == 0 ? 1 : 0);

    while (x + y >= 0 && x <= z) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        x = 2 * x + y;
        y = y + 1;

        new_rank1 = z - x;
        new_rank2 = (y < 0) ? -y : (y == 0 ? 1 : 0);

        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x + y >= 0 && x <= z));
    }
    return 0;
}


