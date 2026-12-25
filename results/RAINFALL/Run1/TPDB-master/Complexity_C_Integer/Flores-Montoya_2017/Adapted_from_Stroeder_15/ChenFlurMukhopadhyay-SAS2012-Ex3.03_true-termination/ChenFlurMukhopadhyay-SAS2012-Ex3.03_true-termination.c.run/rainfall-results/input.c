#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = x;
    int new_rank2 = z;
    // >>> Infill Update Begin <<<
    while (x > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        x = x + y;
        y = y + z;
        z = z - 1;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0;
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > 0));
        new_rank1 = x;
        new_rank2 = z;
    }
    return 0;
}
