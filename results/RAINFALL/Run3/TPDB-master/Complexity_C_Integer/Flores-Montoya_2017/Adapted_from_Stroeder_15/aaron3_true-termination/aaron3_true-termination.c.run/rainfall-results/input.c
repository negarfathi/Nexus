#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int tx){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = z;
    int new_rank2 = tx + z - y;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    while (x >= y && x <= tx + z) {
        if (__VERIFIER_nondet_int() != 0) {
            z = z - 1;
            tx = x;
            x = __VERIFIER_nondet_int();
        } else {
            y = y + 1;
        }
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(old_rank2 > new_rank2 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= y && x <= tx + z));
    }
    return 0;
}
