#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x - y - 1;
    while (x > 0 && x > y) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        y = y + x;
        // >>> Infill Update End <<<
        new_rank1 = x - y - 1;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0 && x > y));
    }
    return 0;
}


