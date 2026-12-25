#include <stdlib.h>
extern int __VERIFIER_nondet_int(void);

int foo(int i){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = -i;
    int new_rank2 = (i == -5) ? 1 : 0;
    while (i < 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        if (i != -5) {
            i = i+1;
        }
        new_rank1 = -i;
        new_rank2 = (i == -5) ? 1 : 0;
        // >>> Infill Assert <<<
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i < 0));
    }
    return 0;
}


