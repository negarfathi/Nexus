#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int c){
    i = 0;
    c = 0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = 20 - i;
    int new_rank2 = c;
    while (i < 20) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        i = i + 1;
        if (i <= 10) {
        } else {
            c = c + 1;
        }
        // Update ranking variables after loop body
        new_rank1 = 20 - i;
        new_rank2 = c;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert(old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i < 20));
    }
    return 0;
}


