#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main()
{
    int x, y;
    int z;

    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();

    int old_rank1, old_rank2;
    int new_rank1 = (x < y) ? x : y;
    int new_rank2 = (x < y) ? y : x;

    while (y > 0 && x > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        if (x > y) {
            z = y;
        } else {
            z = x;
        }

        if (__VERIFIER_nondet_int() != 0) {
            y = y + x;
            x = z - 1;
            z = y + z;
        } else {
            x = y + x;
            y = z - 1;
            z = x + z;
        }

        new_rank1 = (x < y) ? x : y;
        new_rank2 = (x < y) ? y : x;

        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(y > 0 && x > 0));
    }

    return 0;
}


