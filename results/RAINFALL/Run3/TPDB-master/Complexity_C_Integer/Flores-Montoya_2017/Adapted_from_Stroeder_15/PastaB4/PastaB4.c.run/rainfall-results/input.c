#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int t){
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = x - y;
    while (x > y) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        t = x;
        x = y;
        y = t;
        // >>> Infill Update End <<<
        new_rank1 = x - y;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > y));
    }
    return 0;
}
