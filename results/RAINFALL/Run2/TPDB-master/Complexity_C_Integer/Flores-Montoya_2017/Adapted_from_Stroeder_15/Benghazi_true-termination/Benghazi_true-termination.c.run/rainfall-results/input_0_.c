#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int d1,int d2,int d1old){
    d1 = 73;
    d2 = 74;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x;
    // >>> Infill Update Begin <<<
    // (no code)
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    // (no code)
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        x = x - d1;
        d1old = d1;
        d1 = d2 + 1;
        d2 = d1old + 1;
        // >>> Infill Assert <<<
        new_rank1 = x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0));
    }
    return 0;
}

