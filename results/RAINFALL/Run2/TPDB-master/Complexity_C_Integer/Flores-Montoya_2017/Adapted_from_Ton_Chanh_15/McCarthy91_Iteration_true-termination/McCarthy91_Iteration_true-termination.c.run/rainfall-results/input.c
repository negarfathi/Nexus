#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int n){
    c = 1;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1, new_rank2;
    new_rank1 = (n <= 100) ? (100 - n) : 0;
    new_rank2 = (n > 100) ? c : 0;
    // >>> Infill Define <<<
    while (c > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update Begin <<<
        if (n > 100) {
            n = n - 10;
            c = c - 1;
        } else {
            n = n + 11;
            c = c + 1;
        }
        // >>> Infill Update End <<<
        new_rank1 = (n <= 100) ? (100 - n) : 0;
        new_rank2 = (n > 100) ? c : 0;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert(new_rank1 >= 0);
        //@ assert(new_rank2 >= 0);
        // >>> Infill Assert <<<
    }
    return 0;
}
