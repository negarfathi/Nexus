#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int i){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = y - x;
    int new_rank2 = y - z;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    i = i + 1;
    if (z > x) {
        x = x + 1;
    } else {
        z = z + 1;
    }
    // >>> Infill Assert <<<
    //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x < y));
    while (x < y) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        i = i + 1;
        if (z > x) {
            x = x + 1;
        } else {
            z = z + 1;
        }
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x < y));
        new_rank1 = y - x;
        new_rank2 = y - z;
    }
    return 0;
}
