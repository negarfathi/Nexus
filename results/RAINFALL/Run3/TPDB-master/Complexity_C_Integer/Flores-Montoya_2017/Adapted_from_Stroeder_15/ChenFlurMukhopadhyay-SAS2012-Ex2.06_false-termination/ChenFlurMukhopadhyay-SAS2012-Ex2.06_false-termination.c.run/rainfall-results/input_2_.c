#include <stdlib.h>
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int oldx){
    // Precondition that guarantees termination
    //@ assert(x <= 0 || y <= 0);
    int old_rank1, old_rank2;
    int new_rank1 = 4*x + y;
    int new_rank2 = y;
    while (4*x + y > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        oldx = x;
        x = -2*oldx + 4*y;
        y = 4*oldx;
        new_rank1 = 4*x + y;
        new_rank2 = y;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(4*x + y > 0));
    }
    return 0;
}

