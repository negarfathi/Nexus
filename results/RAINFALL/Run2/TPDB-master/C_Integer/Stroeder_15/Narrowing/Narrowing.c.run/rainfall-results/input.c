#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int range;
    int up;
    i = __VERIFIER_nondet_int();
    range = 20;
    up = 0;
    
// >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = range;
    int new_rank2 = i;
// >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
// >>> Infill Update End <<<
        if (i == 0) {
            up = 1;
        }
        if (i == range) {
            up = 0;
        }
        if (up == 1) {
            i = i+1;
        }
        if (up == 0) {
            i = i-1;
        }
        if (i == range-2) {
            range = range-1;
        }
        new_rank1 = range;
        new_rank2 = i;
// >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert(new_rank1 >= 0 && new_rank2 >= 0 || !(0 <= i && i <= range));
    }
    
    return 0;
}
