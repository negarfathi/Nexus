#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    if (y > 0) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = x - z;
        // >>> Infill Update Begin <<<
        while (x >= z) {
            old_rank1 = new_rank1;
            // >>> Infill Update End <<<
            z = z+y;
            new_rank1 = x - z;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= z));
        }
    }
    return 0;
}


