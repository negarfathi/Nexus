#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int oldx){
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = x;
    while (x > 1 && 2*x <= oldx) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        oldx = x;
        x = __VERIFIER_nondet_int();
        new_rank1 = x;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 1 && 2*x <= oldx));
    }
    return 0;
}
