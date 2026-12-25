#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (y < 0) ? (-y) : 0;
    int new_rank2 = z - x + (y == 0 ? 1 : 0);
    while (x >= 0 && x <= z) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        x = 2*x + y;
        y = y + 1;
        // compute new ranking values
        new_rank1 = (y < 0) ? (-y) : 0;
        new_rank2 = z - x + (y == 0 ? 1 : 0);
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0 && x <= z));
    }
    return 0;
}
