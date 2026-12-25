#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    int z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = y - x;
    int new_rank2 = y - z;
    // >>> Infill Define <<<
    while (x < y) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update Begin <<<
        if (x < z) {
            x = x+1;
        } else {
            z = z+1;
        }
        // >>> Infill Update End <<<
        new_rank1 = y - x;
        new_rank2 = y - z;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1);
        //@ assert(new_rank1 >= 0 || !(x < y));
    }
    
    return 0;
}
