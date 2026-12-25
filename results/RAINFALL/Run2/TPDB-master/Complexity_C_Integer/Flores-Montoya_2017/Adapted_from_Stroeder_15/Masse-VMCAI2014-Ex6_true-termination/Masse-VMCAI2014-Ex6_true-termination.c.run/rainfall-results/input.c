#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (y > 0) ? y : 0;
    int new_rank2 = x;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    x = x + y;
    if (y >= 0) {
        y = y - 1;
    }
    new_rank1 = (y > 0) ? y : 0;
    new_rank2 = x;
    // >>> Infill Assert <<<
    //@ assert((old_rank1 >= 0 && old_rank2 >= 0) && ((old_rank1 > new_rank1 && old_rank1 > 0) || (old_rank1 <= 0 && old_rank2 > new_rank2)));
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0));
    }
return 0;
}
