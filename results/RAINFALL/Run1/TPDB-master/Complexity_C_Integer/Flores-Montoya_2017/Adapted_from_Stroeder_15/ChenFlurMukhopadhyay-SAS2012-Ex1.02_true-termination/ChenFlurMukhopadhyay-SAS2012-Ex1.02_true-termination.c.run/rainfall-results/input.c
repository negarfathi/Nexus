#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int oldx){
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = 100 - oldx;
    while (x > 0 && x < 100 && x >= 2*oldx + 10) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        oldx = x;
        x = __VERIFIER_nondet_int();
        // >>> Infill Update End <<<
        new_rank1 = 100 - oldx;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0 && x < 100 && x >= 2*oldx + 10));
    }
    return 0;
}