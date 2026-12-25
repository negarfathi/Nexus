#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x + y + z + (z < 0 ? -z : 0);
    while (x >= 0 && x + y >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        x = x + y + z;
        y = -z - 1;
        new_rank1 = x + y + z + (z < 0 ? -z : 0);
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0 && x + y >= 0));
    }
    return 0;
}


