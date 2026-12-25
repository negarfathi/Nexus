#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = y;
    int new_rank2 = x;
    while (x >= 2) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // body
        x = x - 1;
        y = y + x;
        while (y >= x + 1 && __VERIFIER_nondet_int() != 0) {
            y = y - 1;
            while (y >= x + 3 && __VERIFIER_nondet_int() != 0) {
                x = x + 1;
                y = y - 2;
            }
            y = y - 1;
        }
        x = x - 1;
        y = y - x;
        // >>> Infill Update End <<<
        new_rank1 = y;
        new_rank2 = x;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 2));
    }
    return 0;
}
