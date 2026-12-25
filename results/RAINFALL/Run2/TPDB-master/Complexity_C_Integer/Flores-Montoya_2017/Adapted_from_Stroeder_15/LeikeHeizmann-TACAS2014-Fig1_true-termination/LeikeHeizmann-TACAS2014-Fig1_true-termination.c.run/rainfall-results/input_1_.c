#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int q,int y){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = q + y*(y-3)/2;
    while (q > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        q = q - y;
        y = y + 1;
        new_rank1 = q + y*(y-3)/2;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(q > 0));
    }
    return 0;
}

