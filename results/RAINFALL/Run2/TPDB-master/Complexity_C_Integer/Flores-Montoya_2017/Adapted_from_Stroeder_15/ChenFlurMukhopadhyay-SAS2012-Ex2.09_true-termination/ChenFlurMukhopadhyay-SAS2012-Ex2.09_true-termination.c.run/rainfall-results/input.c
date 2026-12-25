#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int n){
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = n - x;
    while (x > 0 && x < n) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        x = -x + y - 5;
        y = 2*y;
        // >>> Infill Assert <<<
        new_rank1 = old_rank1 - 1;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0 && x < n));
    }
    return 0;
}
