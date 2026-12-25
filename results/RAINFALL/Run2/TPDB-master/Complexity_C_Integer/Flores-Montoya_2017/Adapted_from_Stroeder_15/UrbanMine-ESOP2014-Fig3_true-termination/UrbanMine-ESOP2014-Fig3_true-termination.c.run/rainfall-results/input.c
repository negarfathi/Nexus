#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = y;
    int new_rank2 = (x >= 0 ? x : -x);
    while (x != 0 && y > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // loop body
        if (x > 0) {
            if (__VERIFIER_nondet_int() != 0) {
                x = x - 1;
                y = __VERIFIER_nondet_int();
            } else {
                y = y - 1;
            }
        } else {
            if (__VERIFIER_nondet_int() != 0) {
                x = x + 1;
            } else {
                y = y - 1;
                x = __VERIFIER_nondet_int();
            }       
        }
        // >>> Infill Update End <<<
        new_rank1 = y;
        new_rank2 = (x >= 0 ? x : -x);
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x != 0 && y > 0));
    }
    return 0;
}
