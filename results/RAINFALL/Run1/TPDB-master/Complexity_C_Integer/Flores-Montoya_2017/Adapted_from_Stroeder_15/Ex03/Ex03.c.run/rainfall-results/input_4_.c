#include <stdlib.h>
extern int __VERIFIER_nondet_int(void);

int foo(int i){
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = -i;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i < 0));
    //@ assert(i != -5);
    while (i < 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        if (i != -5) {
            i = i+1;
        }
        new_rank1 = -i;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < 0));
    }
    return 0;
}


