#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int N){
    i = N;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = i;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    j = N;
    while (j > 0) {
        j = j - 1;
    }
    i = i - 1;
    // >>> Infill Update End <<<
    new_rank1 = i;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i > 0));
    }
    return 0;
}
