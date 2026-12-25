#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int u,int v,int w,int x,int y,int z){
    u = x;
    v = y;
    w = z;
    c = 0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (z > 1) ? z-1 : 0;
    int new_rank2 = x - y;
    // >>> Infill Update Begin <<<
    while (x >= y) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        c = c + 1;
        if (z > 1) {
            z = z - 1;
            x = x + z;
        } else {
            y = y + 1;
        }
        // >>> Infill Update End <<<
        new_rank1 = (z > 1) ? z-1 : 0;
        new_rank2 = x - y;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= y));
    }
    return 0;
}

