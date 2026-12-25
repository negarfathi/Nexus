#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int k,int t){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = k - j;
    int new_rank2 = 100 - i;
    // >>> Infill Define <<<
    while (i <= 100 && j <= k) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update Begin <<<
        i = j;
        j = i + 1;
        k = k - 1;
        // >>> Infill Update End <<<
        new_rank1 = k - j;
        new_rank2 = 100 - i;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(i <= 100 && j <= k));
        // >>> Infill Assert <<<
    }
    return 0;
}


