#include <stdlib.h>

/*
 * Program from Fig.1 of
 * 2001TACAS - Colon,Sipma - Synthesis of Linear Ranking Functions
 *
 * Date: 2014-06-21
 * Author: Caterina Urban, Matthias Heizmann
 *
 */

extern int __VERIFIER_nondet_int(void);

int main() {
    int k, i, j, tmp;
    k = __VERIFIER_nondet_int();
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    int old_rank1, new_rank1;
    new_rank1 = k - i - j + 100;
    while (i <= 100 && j <= k) {
        old_rank1 = new_rank1;
        tmp = i;
        i = j;
        j = tmp + 1;
        k = k - 1;
        new_rank1 = k - i - j + 100;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i <= 100 && j <= k));
    }
    return 0;
}
