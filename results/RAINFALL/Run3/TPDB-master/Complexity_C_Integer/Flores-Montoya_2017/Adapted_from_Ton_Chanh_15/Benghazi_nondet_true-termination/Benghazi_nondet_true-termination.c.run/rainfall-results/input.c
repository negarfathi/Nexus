#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int d1,int d2,int d1old){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = (d1 <= 0) ? -d1 : x;
    // >>> Infill Update Begin <<<
    // (No additional updates needed for ranking variables)
    // >>> Infill Update End <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        x = x - d1;
        d1old = d1;
        d1 = d2 + 1;
        d2 = d1old + 1;
        // Update ranking variables after program updates
        new_rank1 = (d1 <= 0) ? -d1 : x;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0));
    }
    return 0;
}


