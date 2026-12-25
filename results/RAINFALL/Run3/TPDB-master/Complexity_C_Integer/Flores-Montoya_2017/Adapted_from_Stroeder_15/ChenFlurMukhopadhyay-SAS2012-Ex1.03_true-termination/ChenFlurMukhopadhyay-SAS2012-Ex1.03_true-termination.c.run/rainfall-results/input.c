#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int oldx){
    int old_rank1, new_rank1;
    new_rank1 = (x > 1 && -2*x == oldx) ? 1 : 0;
    while (x > 1 && -2*x == oldx) {
        old_rank1 = new_rank1;
        oldx = x;
        x = __VERIFIER_nondet_int();
        new_rank1 = (x > 1 && -2*x == oldx) ? 1 : 0;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 1 && -2*x == oldx));
    }
    return 0;
}