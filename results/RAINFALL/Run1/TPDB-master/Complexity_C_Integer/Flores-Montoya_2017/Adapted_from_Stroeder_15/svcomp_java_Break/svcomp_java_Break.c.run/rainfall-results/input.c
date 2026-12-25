#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int c){
    i = 0;
    c = 0;
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = 10 - i;
    while (i <= 10) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        i = i + 1;
        c = c + 1;
        new_rank1 = 10 - i;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i <= 10));
    }
    return 0;
}
