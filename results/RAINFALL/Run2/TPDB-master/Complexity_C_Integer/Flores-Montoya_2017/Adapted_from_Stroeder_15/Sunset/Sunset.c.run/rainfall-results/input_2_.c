#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (i > 25) ? 2 : (i == 25) ? 1 : 0;
    int new_rank2 = i;
    while (i > 10) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // loop body
        if (i == 25) {
            i = 30;
        }
        if (i <= 30) {
            i = i-1;
        } else {
            i = 20;
        }
        // >>> Infill Update End <<<
        new_rank1 = (i > 25) ? 2 : (i == 25) ? 1 : 0;
        new_rank2 = i;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i > 10));
    }
    return 0;
}


