#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, tx;
    tx = __VERIFIER_nondet_int();
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();

    int new_rank1 = x - y;
    int old_rank1;
    if (new_rank1 >= 0) old_rank1 = new_rank1 + 1;
    else old_rank1 = 0;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x >= y && tx >= 0));

    while (x >= y && tx >= 0) {
        if (new_rank1 >= 0) old_rank1 = new_rank1 + 1;
        else old_rank1 = 0;

        if (__VERIFIER_nondet_int() != 0) {
            x = x - 1 - tx;
        } else {
            y = y + 1 + tx;
        }

        new_rank1 = x - y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= y && tx >= 0));
    }
    return 0;
}
