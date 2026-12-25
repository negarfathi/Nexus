#include <stdlib.h>
extern int __VERIFIER_nondet_int(void);

int foo(int j,int i,int fac){
    i = 1;
    fac = 1;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = j - fac * i;
    while (fac != j) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        fac = fac * i;
        i = i+1;
        // >>> Infill Assert <<<
        new_rank1 = j - fac * i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(fac != j));
    }
    return 0;
}

