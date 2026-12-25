#include <stdlib.h>

/*
 * Program depicted in Fig.8a of
 * 2013TACAS - Cook,See,Zuleger - Ramsey vs. Lexicographic Termination Proving
 *
 * Date: 2014
 * Author: Caterina Urban
 */


extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    x = __VERIFIER_nondet_int();
    int old_rank1;
    int new_rank1 = (x >= 0 ? x : -x);
    while (x != 0) {
        old_rank1 = new_rank1;
        if (x > 0) {
            x = x - 1;
        } else {
            x = x + 1;
        }
        new_rank1 = (x >= 0 ? x : -x);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x != 0));
    }
    return 0;
}


