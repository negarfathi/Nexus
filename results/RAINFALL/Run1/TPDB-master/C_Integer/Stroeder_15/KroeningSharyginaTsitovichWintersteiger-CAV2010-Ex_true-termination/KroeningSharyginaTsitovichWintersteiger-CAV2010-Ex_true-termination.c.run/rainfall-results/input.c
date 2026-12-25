#include <stdlib.h>

/*
 * Program from the example (without number) of
 * 2010CAV - Kroening,Sharygina,Tsitovich,Wintersteiger - Termination Analysis with Compositional Transition Invariants
 *
 * Date: 2014
 * Author: Caterina Urban
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();
    int old_rank1;
    int new_rank1 = 255 - i;
    while (i < 255) {
        old_rank1 = new_rank1;
        if (__VERIFIER_nondet_int() != 0) {
            i = i + 1;
        } else {
            i = i + 2;
        }
        new_rank1 = 255 - i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < 255));
    }
    return 0;
}


