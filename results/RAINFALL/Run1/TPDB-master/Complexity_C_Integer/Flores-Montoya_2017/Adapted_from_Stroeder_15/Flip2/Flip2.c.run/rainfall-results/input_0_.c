#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int t){
    t = 0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = i;
    int new_rank2 = j;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    while (i > 0 && j > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        if (i < j) {
            t = i;
            i = j;
            j = t;
        } else {
            if (i > j) {
                j = i;
            } else {
                i = i-1;
            }
        }
        // >>> Infill Update End <<<
        new_rank1 = i;
        new_rank2 = j;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(i > 0 && j > 0));
    }
    return 0;
}


