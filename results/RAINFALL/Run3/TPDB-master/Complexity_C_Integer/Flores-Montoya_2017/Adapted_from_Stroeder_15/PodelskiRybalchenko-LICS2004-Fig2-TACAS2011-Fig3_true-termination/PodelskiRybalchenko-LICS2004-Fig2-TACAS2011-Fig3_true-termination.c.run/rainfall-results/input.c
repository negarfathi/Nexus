#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int oldx,int oldy){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = x;
    int new_rank2 = x + y;
    while (x > 0 && y > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        oldx = x;
        oldy = y;
        if (__VERIFIER_nondet_int() != 0) {
            x = oldx - 1;
            y = oldx;
        } else {
            x = oldy - 2;
            y = oldx + 1;
        }
        // >>> Infill Update End <<<
        new_rank1 = x;
        new_rank2 = x + y;
        // >>> Infill Assert <<<
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0;
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x > 0 && y > 0));
    }
    return 0;
}
