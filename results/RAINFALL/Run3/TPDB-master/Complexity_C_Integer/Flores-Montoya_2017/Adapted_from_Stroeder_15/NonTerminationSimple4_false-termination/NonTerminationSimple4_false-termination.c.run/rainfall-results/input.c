#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
if (y >= 5) {
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = x;
    int new_rank2 = y;
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        y = y - 1;
        new_rank1 = x;
        new_rank2 = y;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0));
    }
}
return 0;
}

