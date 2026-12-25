#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int d1,int d2,int d1old){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (d1 <= 0) ? -d1 : 0;
    int new_rank2 = x;
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        x = x - d1;
        d1old = d1;
        d1 = d2 + 1;
        d2 = d1old + 1;
        // Update ranking variables after program updates
        new_rank1 = (d1 <= 0) ? -d1 : 0;
        new_rank2 = x;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0));
    }
    return 0;
}


