#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x, int y, int z, int oldx) {
    int old_rank1;
    int new_rank1 = y - oldx;          // initial ranking value

    while (x > 0 && x < y && x > 2 * oldx) {
        old_rank1 = new_rank1;         // store previous ranking
        oldx = x;                      // update oldx to current x
        x = __VERIFIER_nondet_int();   // nondeterministic new x
        y = z;                         // y remains constant (z)
        new_rank1 = y - oldx;          // new ranking after update

        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0 && x < y && x > 2 * oldx));
    }
    return 0;
}