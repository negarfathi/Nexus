#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int a,int b,int olda){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = a - 7;
    while (a >= 7) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        olda = a;
        a = b;
        b = olda + 1;
        new_rank1 = a - 7;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(a >= 7));
    }
    return 0;
}


