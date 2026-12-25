#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int d1,int d2,int d1old){
    int old_rank1, old_rank2;
    int new_rank1 = x;
    int new_rank2 = d1;
    while (x >= 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        x = x - d1;
        d1old = d1;
        d1 = d2 + 1;
        d2 = d1old + 1;
        new_rank1 = x;
        new_rank2 = d1;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0));
    }
    return 0;
}

