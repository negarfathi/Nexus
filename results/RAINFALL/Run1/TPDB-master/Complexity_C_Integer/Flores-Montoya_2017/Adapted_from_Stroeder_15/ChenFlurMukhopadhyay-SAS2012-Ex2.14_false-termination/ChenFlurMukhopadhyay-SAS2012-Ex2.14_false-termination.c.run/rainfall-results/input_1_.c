#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    // Phase 1: use the distance from the fixed point 5*y
    int new_rank1 = (x > 5*y) ? (x - 5*y) : (5*y - x);
    // Phase 2: keep the current value of y (constant during the loop)
    int new_rank2 = y;
    while (x > 0 && y > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        x = 10*y - 2*x;
        new_rank1 = (x > 5*y) ? (x - 5*y) : (5*y - x);
        new_rank2 = y;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
        //@ assert((new_rank2 >= 0) || !(x > 0 && y > 0));
    }
    return 0;
}


