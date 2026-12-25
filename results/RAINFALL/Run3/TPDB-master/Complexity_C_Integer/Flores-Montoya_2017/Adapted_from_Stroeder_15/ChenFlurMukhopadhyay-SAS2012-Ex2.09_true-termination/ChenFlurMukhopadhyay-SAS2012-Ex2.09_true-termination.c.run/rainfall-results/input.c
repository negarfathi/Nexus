#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int n){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = x;
    int new_rank2 = n - x;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    while (x > 0 && x < n) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        x = -x + y - 5;
        y = 2*y;
        // >>> Infill Update Begin <<<
        new_rank1 = x;
        new_rank2 = n - x;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > 0 && x < n));
    }
    return 0;
}


