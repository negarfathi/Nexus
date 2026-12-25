#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int res){
    res = 0;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = y + x + (x>0?x:-x) + (y>0?y:-y);
    while (y > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;

        z = x;
        x = y-1;
        y = z;
        res = res+1;
        // >>> Infill Update End <<<
        new_rank1 = y + x + (x>0?x:-x) + (y>0?y:-y);
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(y > 0));
    }
    res = res + x;
    return 0;
}


