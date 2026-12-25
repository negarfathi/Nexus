#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    if (x + y <= 0) { 
        // >>> Infill Define <<<
        int old_rank1, old_rank2;
        int new_rank1 = x;
        int new_rank2 = -(x + y);
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        x = x + x + y;
        y = y - 1;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > 0));
        // >>> Infill Update Begin <<<
        new_rank1 = x;
        new_rank2 = -(x + y);
        // >>> Infill Update End <<<
    }
    return 0;
}
