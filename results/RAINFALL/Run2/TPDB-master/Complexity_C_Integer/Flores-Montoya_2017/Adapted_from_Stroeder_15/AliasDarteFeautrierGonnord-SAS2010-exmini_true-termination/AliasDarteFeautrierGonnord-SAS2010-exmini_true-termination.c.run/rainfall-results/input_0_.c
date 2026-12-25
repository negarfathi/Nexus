#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int k,int tmp){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = k - i - j + 100;
    while (i <= 100 && j <= k) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        tmp = i;
        i = j;
        j = tmp + 1;
        k = k - 1;
        new_rank1 = k - i - j + 100;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i <= 100 && j <= k));
    }
    return 0;
}

