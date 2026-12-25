#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = x - 5*y;
    int new_rank2 = 5*y - x;
    while (x > 0 && y > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        x = 10*y - 2*x;
        new_rank1 = x - 5*y;
        new_rank2 = 5*y - x;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
        //@ assert((new_rank2 >= 0) || !(x > 0 && y > 0));
    }
    return 0;
}


