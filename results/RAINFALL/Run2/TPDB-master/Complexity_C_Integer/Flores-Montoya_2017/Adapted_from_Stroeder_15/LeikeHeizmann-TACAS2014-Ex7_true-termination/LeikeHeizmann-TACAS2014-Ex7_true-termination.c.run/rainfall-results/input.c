#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int q,int z){
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = q + (z > 0 ? z - 1 : -z - 1);
    int new_rank2 = (z > 0 ? z - 1 : -z - 1);
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    q = q + z - 1;
    z = -z;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert(new_rank1 >= 0 || !(q > 0));
    return 0;
}
