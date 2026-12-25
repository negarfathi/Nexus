#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int y,int z){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = y;
    int new_rank2 = z;
    while (z >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        y = y - 1;
        if (y >= 0) {
            z = __VERIFIER_nondet_int();
        } else {
            z = z - 1;
        }
        new_rank1 = y;
        new_rank2 = z;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
        //@ assert((new_rank2 >= 0) || !(z >= 0));
    }
    return 0;
}

