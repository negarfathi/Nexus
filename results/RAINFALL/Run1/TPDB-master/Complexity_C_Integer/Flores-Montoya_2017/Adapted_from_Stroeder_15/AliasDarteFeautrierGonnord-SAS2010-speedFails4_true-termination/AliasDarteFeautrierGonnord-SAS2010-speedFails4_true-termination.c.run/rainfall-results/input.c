#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int x,int n,int b,int t){
    if (b >= 1) {
        t = 1;
    } else {
        t = -1;
    }
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = n - x;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    while (x <= n) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        if (b >= 1) {
            x = x + t;
        } else {
            x = x - t;
        }
        new_rank1 = n - x;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x <= n));
    }
    return 0;
}


