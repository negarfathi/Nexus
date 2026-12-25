#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = y - z;
    int new_rank2 = x - z;
    while (x > z) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        while (y > z) {
            y = y-1;
        }
        x = x-1;
        new_rank1 = y - z;
        new_rank2 = x - z;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > 0 && old_rank1 > new_rank1) || (old_rank1 <= 0 && old_rank2 > new_rank2));
        //@ assert(new_rank1 >= 0 || !(y > z));
        //@ assert((new_rank2 >= 0) || !(x > z));
    }
    return 0;
}
