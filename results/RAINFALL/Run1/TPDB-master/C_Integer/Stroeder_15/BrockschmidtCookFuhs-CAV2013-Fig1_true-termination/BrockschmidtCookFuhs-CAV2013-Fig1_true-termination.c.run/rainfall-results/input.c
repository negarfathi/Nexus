#include <stdlib.h>

/*
 * Program from Fig.1 of
 * 2013CAV - Brockschmidt,Cook,Fuhs - Better termination proving through cooperation
 *
 * Date: 12.12.2013
 * Author: heizmann@informatik.uni-freiburg.de
 *
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int i, j, n;
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    n = __VERIFIER_nondet_int();
    int old_rank1, new_rank1;
    new_rank1 = n - i;
    while (i < n) {
        old_rank1 = new_rank1;
        j = 0;
        while (j <= i) {
            j = j + 1;
        }
        i = i + 1;
        new_rank1 = n - i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < n));
    }
    return 0;
}
