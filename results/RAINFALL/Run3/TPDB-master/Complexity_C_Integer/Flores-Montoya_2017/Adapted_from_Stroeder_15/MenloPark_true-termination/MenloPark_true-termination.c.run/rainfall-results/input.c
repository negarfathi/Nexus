#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    y = 100;
    z = 1;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        x = x - y;
        y = y - z;
        z = -z;
        // >>> Infill Update End <<<
        new_rank1 = x;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0));
    }
    return 0;
}


