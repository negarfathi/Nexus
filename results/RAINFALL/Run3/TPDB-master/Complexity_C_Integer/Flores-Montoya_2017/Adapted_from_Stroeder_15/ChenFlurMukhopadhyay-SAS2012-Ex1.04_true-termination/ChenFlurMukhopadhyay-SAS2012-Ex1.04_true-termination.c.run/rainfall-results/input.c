#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int oldx){
    int old_rank1, old_rank2;
    int new_rank1 = oldx;
    int new_rank2 = x;
    while (x > 1 && 2*x <= oldx) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        oldx = x;
        x = __VERIFIER_nondet_int();
        new_rank1 = oldx;
        new_rank2 = x;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > 1 && 2*x <= oldx));
    }
    return 0;
}


