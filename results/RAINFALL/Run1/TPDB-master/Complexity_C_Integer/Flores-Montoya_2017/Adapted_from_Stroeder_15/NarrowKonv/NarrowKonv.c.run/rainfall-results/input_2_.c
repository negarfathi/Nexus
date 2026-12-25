#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int range){
    range = 20;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = range;
    int new_rank2 = range - i;
    while (0 <= i && i <= range) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        if (!(0 == i && i == range)) {
            if (i == range) {
                i = 0;
                range = range-1;
            } else {
                i = i+1;
            }
        }
        // >>> Infill Assert <<<
        new_rank1 = range;
        new_rank2 = range - i;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(0 <= i && i <= range));
    }
    return 0;
}


