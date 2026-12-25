#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main ()
{
    int x, b;
    x = __VERIFIER_nondet_int();
    b = __VERIFIER_nondet_int();

    int old_rank1;
    int new_rank1 = (x >= 0) ? (x + 1) : 0;

    while (b != 0 && x >= 0) {
        old_rank1 = new_rank1;

        b = __VERIFIER_nondet_int();
        x = x - 1;

        if (x >= 0) {
            b = 1;
        } else {
            b = 0;
        }

        new_rank1 = (x >= 0) ? (x + 1) : 0;

        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(b != 0));
    }

    return 0;
}
