#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int q,int z){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = 2*q + z;
    int new_rank2 = q;
    while (q > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        q = q + z - 1;
        z = -z;
        // >>> Infill Assert <<<
        new_rank1 = 2*q + z;
        new_rank2 = q;
        //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
        //@ assert((new_rank2 >= 0) || !(q > 0));
    }
    return 0;
}


