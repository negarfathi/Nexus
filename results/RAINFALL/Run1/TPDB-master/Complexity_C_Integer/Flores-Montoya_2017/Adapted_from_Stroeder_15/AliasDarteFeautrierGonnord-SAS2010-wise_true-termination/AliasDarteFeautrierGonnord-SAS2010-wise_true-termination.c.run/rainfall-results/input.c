#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    if (x >= 0 && y >= 0) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = (x > y) ? (x - y) : (y - x);
        while (x - y > 2 || y - x > 2) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update End <<<
            if (x < y) {
                x = x + 1;
            } else {
                y = y + 1;
            }
            new_rank1 = (x > y) ? (x - y) : (y - x);
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x - y > 2 || y - x > 2));
        }
    }
    return 0;
}


