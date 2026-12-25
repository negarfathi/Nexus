#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, z;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = z - x;
    int new_rank2 = -(x + y);
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
    //@ assert(new_rank1 >= 0 && new_rank2 >= 0 || !(x + y >= 0 && x <= z));
    while (x + y >= 0 && x <= z) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        x = 2*x + y;
        y = y + 1;
        // >>> Infill Assert <<<
        new_rank1 = z - x;
        new_rank2 = -(x + y);
        //@ assert(old_rank1 > new_rank1 || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert(new_rank1 >= 0 && new_rank2 >= 0 || !(x + y >= 0 && x <= z));
    }
    return 0;
}
