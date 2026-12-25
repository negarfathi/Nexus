#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = y - x;
    int new_rank2 = (y - x)*(y - x) + (z - x)*(z - x);
    while (x < y) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        if (x < z) {
            x = x+1;
        } else {
            z = z+1;
        }
        // >>> Infill Assert <<<
        new_rank1 = y - x;
        new_rank2 = (y - x)*(y - x) + (z - x)*(z - x);
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x < y));
    }
    return 0;
}


