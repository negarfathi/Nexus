#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    x = 0;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x;
    // >>> Infill Define End <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update Begin End <<<
        x = x - 1;
        // >>> Infill Update End <<<
        new_rank1 = x;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0));
        // >>> Infill Assert End <<<
    }
    return 0;
}


