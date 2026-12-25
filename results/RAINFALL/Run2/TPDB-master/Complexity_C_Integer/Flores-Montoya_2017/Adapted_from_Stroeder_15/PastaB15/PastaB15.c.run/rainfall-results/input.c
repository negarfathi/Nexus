#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = x - z;
    while (x == y && x > z) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        while (y > z) {
            x = x-1;
            y = y-1;
        }
        new_rank1 = x - z;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x == y && x > z));
    }
    return 0;
}