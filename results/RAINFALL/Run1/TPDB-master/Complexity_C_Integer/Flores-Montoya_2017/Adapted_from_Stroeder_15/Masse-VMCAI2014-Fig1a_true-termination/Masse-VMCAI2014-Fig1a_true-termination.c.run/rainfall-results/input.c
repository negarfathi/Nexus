#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = a;
    int new_rank2 = (b >= 0) ? 0 : 1;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    a = a + b;
    if (b >= 0) {
        b = -b - 1;
    } else {
        b = -b;
    }
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(a >= 0));
    // Update ranking variables for next iteration
    new_rank1 = a;
    new_rank2 = (b >= 0) ? 0 : 1;
    return 0;
}
