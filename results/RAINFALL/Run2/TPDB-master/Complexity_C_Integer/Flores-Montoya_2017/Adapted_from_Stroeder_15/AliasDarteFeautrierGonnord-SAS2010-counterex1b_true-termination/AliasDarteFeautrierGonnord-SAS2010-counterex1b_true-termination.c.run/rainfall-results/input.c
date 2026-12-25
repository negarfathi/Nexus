#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int n){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    while (y >= 0 && __VERIFIER_nondet_int() != 0) {
        y = y - 1;
    }
    x = x - 1;
    new_rank1 = x;
    while (y <= n && __VERIFIER_nondet_int() != 0) {
        y = y + 1;
    }
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x >= 0));
    }
    return 0;
}
