#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int c){
    c = 0;
    i = 0;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = 100 - i;
    while (i < 100) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        c = c + 1;
        i = i + 1;
        // >>> Infill Update End <<<
        new_rank1 = 100 - i;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < 100));
    }
    j = 5;
    while (j < 21) {
        c = c + 1;
        j = j + 3;
    }
    return 0;
}


