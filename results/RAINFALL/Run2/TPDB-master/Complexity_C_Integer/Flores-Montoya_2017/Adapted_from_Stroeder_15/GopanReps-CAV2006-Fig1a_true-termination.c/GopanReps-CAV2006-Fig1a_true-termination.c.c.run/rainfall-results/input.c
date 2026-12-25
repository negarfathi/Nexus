#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    x = 0;
    y = 0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = 51 - x;
    int new_rank2 = y;
    // >>> Infill Update Begin <<<
    // (no code before loop)
    // >>> Infill Update End <<<
    while (y >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (x <= 50) {
            y = y + 1;
        } else {
            y = y - 1;
        }
        x = x + 1;
        new_rank1 = 51 - x;
        new_rank2 = y;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
        //@ assert((new_rank2 >= 0) || !(y >= 0));
    }
    return 0;
}


