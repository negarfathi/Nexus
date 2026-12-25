#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int oldx){
    int old_rank1;
    int new_rank1 = y - x;
    while (x > 0 && x < y && x > 2*oldx) {
        old_rank1 = new_rank1;
        oldx = x;
        x = __VERIFIER_nondet_int();
        y = z;
        new_rank1 = y - x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0 && x < y && x > 2*oldx));
    }
    return 0;
}


