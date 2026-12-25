#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int q,int y){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = q;
    // >>> Infill Define <<<
    while (q > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update Begin <<<
        if (y > 0) {
            q = q - y - 1;
        } else {
            q = q + y - 1;
        }
        // >>> Infill Update End <<<
        new_rank1 = q;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(q > 0));
        // >>> Infill Assert <<<
    }
    return 0;
}


