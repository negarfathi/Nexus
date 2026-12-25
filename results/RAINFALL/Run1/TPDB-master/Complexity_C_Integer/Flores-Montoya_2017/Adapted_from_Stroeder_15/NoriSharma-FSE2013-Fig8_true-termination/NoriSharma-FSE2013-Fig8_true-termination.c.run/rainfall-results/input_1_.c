#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int u,int v,int w,int x,int y,int z){
    u = x;
    v = y;
    w = z;
    c = 0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (z > 1) ? z : 0;
    int new_rank2 = x - y;
    // >>> Infill Update Begin <<<
    // (no snapshot before loop)
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    // (no assert before loop)
    while (x >= y) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        c = c + 1;
        if (z > 1) {
            z = z - 1;
            x = x + z;
        } else {
            y = y + 1;
        }
        new_rank1 = (z > 1) ? z : 0;
        new_rank2 = x - y;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= y));
    }
    return 0;
}

