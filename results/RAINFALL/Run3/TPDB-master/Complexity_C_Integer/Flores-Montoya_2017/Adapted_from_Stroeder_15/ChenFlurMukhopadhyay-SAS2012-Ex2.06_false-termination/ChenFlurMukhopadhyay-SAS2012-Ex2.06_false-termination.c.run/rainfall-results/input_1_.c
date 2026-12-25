#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int oldx){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = 255*x*x + 272*x*y + 323*y*y;
    while (4*x + y > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        oldx = x;
        x = -2*oldx + 4*y;
        y = 4*oldx;
        new_rank1 = 255*x*x + 272*x*y + 323*y*y;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(4*x + y > 0));
    }
    return 0;
}


