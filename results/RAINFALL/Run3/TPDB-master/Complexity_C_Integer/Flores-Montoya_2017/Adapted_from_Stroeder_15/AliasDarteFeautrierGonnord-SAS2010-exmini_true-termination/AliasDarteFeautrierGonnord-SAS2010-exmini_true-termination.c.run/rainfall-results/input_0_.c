#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int k,int tmp){
    int old_rank1;
    int new_rank1 = k - j + (100 - i);
    old_rank1 = new_rank1;
    while (i <= 100 && j <= k) {
        old_rank1 = new_rank1;
        tmp = i;
        i = j;
        j = tmp + 1;
        k = k - 1;
        new_rank1 = k - j + (100 - i);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i <= 100 && j <= k));
    }
    return 0;
}


