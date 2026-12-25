#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (i >= 0) ? i : -i;
    int new_rank2 = (i == 0) ? 1 : 0;
    // >>> Infill Update Begin <<<
    while (i >= -5 && i <= 5) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        if (i > 0) {
            i = i-1;
        }
        if (i < 0) {
            i = i+1;
        }

        new_rank1 = (i >= 0) ? i : -i;
        new_rank2 = (i == 0) ? 1 : 0;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i >= -5 && i <= 5));
    }
    // >>> Infill Update End <<<
    return 0;
}


