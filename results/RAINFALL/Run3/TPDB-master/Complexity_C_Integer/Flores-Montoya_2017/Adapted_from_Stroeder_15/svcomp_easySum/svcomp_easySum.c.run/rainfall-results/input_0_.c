#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int sum,int bound){
    i = 0;
    sum = 0;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = bound - i;
    while (i<bound) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        sum = sum + i;
        i = i + 1;
        new_rank1 = bound - i;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < bound));
    }
    return 0;
}


