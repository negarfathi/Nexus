#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int k,int ell){
    int old_rank1, old_rank2;
    int new_rank1 = 100 - i;
    int new_rank2 = k - j;
    while (i <= 100 && j <= k) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        ell = i;
        i = j;
        j = ell + 1;
        k = k - 1;
        new_rank1 = 100 - i;
        new_rank2 = k - j;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(i <= 100 && j <= k));
    }
    return 0;
}

