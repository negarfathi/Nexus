#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int oldx){
    int old_rank1, new_rank1;
    new_rank1 = 44 - oldx;
    while (x > 0 && x < 100 && x >= 2*oldx + 10) {
        old_rank1 = new_rank1;
        oldx = x;
        x = __VERIFIER_nondet_int();
        new_rank1 = 44 - oldx;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0 && x < 100 && x >= 2*oldx + 10));
    }
    return 0;
}
