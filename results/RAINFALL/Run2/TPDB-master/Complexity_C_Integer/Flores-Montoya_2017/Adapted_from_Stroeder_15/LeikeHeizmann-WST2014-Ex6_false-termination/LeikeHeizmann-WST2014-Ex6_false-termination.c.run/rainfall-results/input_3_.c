#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = a + b;
    int new_rank2 = 0;
    // >>> Infill Update Begin <<<
    while (a >= 1 && b >= 1) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        a = 2*a;
        b = 3*b;

        new_rank1 = a + b;
        new_rank2 = 0;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(a >= 1 && b >= 1));
    }
    // >>> Infill Update End <<<
    return 0;
}


