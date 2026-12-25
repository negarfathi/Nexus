#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int j;
    i = 0;
    
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = 100 - i;
    int new_rank2 = 1;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    
    j = 0;
    while (j < 1) {
        j = j+1;
    }
    i = i+0;
    // >>> Infill Update End <<<
    new_rank1 = 100 - i;
    new_rank2 = 1 - j;
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(i < 100));
    }
    
    return 0;
}
