#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int oldx,int oldy){
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = x + y + (x - y)*(x - y) + 3*(x - y);
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x > 0 && y > 0));
    while (x > 0 && y > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        oldx = x;
        oldy = y;
        if (__VERIFIER_nondet_int() != 0) {
            x = oldx - 1;
            y = oldx;
        } else {
            x = oldy - 2;
            y = oldx + 1;
        }
        new_rank1 = x + y + (x - y)*(x - y) + 3*(x - y);
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0 && y > 0));
    }
    return 0;
}
