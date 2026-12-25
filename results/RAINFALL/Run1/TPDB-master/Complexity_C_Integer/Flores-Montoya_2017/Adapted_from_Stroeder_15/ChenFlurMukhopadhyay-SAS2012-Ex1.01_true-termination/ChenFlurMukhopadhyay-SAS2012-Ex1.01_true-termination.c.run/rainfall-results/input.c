#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = x;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    x = -2*x + 10;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x > 0));
    new_rank1 = x;
    return 0;
}
