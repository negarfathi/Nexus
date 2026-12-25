#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int oldx){
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = 4*x - 5*y;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    oldx = x;
    x = 2*oldx + 4*y;
    y = 4*oldx;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > 4*x - 5*y && old_rank1 >= 0);
    //@ assert((4*x - 5*y) >= 0 || !(4*oldx - 5*y > 0));
    }
    return 0;
}
