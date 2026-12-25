#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b){
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    // >>> Infill Update Begin <<<
    old_rank1 = a + (b >= 0 ? 2*b : 0);
    // >>> Infill Update End <<<
    a = a + b;
    if (b >= 0) {
        b = -b - 1;
    } else {
        b = -b;
    }
    // >>> Infill Assert <<<
    new_rank1 = a + (b >= 0 ? 2*b : 0);
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(a >= 0));
    return 0;
}
