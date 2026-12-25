#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    if (__VERIFIER_nondet_int() != 0) {
        x = 1;
    } else {
        x = -1;
    }
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = (x==1? (100 - y) : (100 - z));
    int new_rank2 = (x==1? (100 - z) : (100 - y));
    while (y<100 && z<100) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        y = y+x;
        z = z-x;
        // >>> Infill Assert <<<
        new_rank1 = (x==1? (100 - y) : (100 - z));
        new_rank2 = (x==1? (100 - z) : (100 - y));
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(y<100 && z<100));
    }
    return 0;
}


