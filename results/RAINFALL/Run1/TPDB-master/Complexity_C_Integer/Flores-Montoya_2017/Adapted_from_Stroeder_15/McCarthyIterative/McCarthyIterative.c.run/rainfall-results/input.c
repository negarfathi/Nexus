#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int c){
    c = 1;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (x <= 100) ? (100 - x + c) : 0;
    int new_rank2 = c;
    while (c > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (x > 100) {
            x = x-10;
            c = c-1;
        } else {
            x = x+11;
            c = c+1;
        }
        // >>> Infill Update End <<<
        new_rank1 = (x <= 100) ? (100 - x + c) : 0;
        new_rank2 = c;
        // >>> Infill Assert <<<
        //@ assert(((c > 0) && ((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) || (old_rank1 == 0 && old_rank2 > new_rank2))) || !(c > 0));
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(c > 0));
    }
    return 0;
}
