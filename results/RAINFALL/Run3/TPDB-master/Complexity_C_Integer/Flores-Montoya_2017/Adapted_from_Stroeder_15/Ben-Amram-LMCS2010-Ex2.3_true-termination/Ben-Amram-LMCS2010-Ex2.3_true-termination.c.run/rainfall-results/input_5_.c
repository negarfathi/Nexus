#include <stdlib.h>
extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    // >>> Infill Define <<<
    int old_rank1, old_rank2, old_rank3;
    int new_rank1 = x;
    int new_rank2 = y;
    int new_rank3 = z;
    // >>> Infill Update Begin <<<
    // (No update needed here)
    // >>> Infill Update End <<<
    while (x > 0 && y > 0 && z > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        old_rank3 = new_rank3;
        // >>> Infill Update End <<<
        if (y > x) {
            y = z;
            x = __VERIFIER_nondet_int();
            z = x - 1;
        } else {
            z = z - 1;
            x = __VERIFIER_nondet_int();
            y = x - 1;
        }
        // >>> Infill Update Begin <<<
        new_rank1 = x;
        new_rank2 = y;
        new_rank3 = z;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == new_rank1 && old_rank2 == new_rank2 && old_rank3 > new_rank3)) && old_rank1 >= 0 && old_rank2 >= 0 && old_rank3 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0 && new_rank3 >= 0) || !(x > 0 && y > 0 && z > 0));
        // >>> Infill Assert <<<
    }
    return 0;
}


