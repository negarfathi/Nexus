#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int n,int i,int j,int t){
    i = 0;
    j = 1;
    t = 0;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = n - j;
    while (j != n) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        t = j+i;
        i = j;
        j = t;
        new_rank1 = n - j;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(j != n));
    }
    return 0;
}


