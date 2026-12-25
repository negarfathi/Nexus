#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int b){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = (x >= 0) ? (x + 1) : 0;
    while (b != 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        b = __VERIFIER_nondet_int();
        x = x - 1;
        if (x >= 0) {
            b = 1;
        } else {
            b = 0;
        }
        // >>> Infill Update End <<<
        new_rank1 = (x >= 0) ? (x + 1) : 0;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(b != 0));
    }
    return 0;
}


