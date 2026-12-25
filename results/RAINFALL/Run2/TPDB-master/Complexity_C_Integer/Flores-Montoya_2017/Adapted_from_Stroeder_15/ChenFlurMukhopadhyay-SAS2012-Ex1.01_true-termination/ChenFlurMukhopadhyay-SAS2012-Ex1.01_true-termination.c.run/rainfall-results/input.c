#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x){
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = (x > 5) ? 1 : (x == 5 ? 1 : (x == 4 ? 6 : (x == 3 ? 7 : (x == 2 ? 5 : (x == 1 ? 4 : 0)))));
    while (x > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        x = -2*x + 10;
        new_rank1 = (x > 5) ? 1 : (x == 5 ? 1 : (x == 4 ? 6 : (x == 3 ? 7 : (x == 2 ? 5 : (x == 1 ? 4 : 0)))));
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0));
    }
    return 0;
}
