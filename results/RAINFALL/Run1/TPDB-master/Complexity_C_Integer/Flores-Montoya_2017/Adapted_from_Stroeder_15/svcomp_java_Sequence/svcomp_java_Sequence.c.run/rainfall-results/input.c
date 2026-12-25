#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int c){
    c = 0;
    i = 0;
    while (i < 100) {
        c = c + 1;
        i = i + 1;
    }
    j = 5;
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = 21 - j;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    c = c + 1;
    j = j + 3;
    new_rank1 = 21 - j;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(j < 21));
    }
    return 0;
}
