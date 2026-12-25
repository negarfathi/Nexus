#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    if (y < 1) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = x;
        // >>> Infill Update Begin <<<
        while (x >= 0) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            x = x - y;
            // >>> Infill Update End <<<
            new_rank1 = x;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0));
        }
    }
    return 0;
}


