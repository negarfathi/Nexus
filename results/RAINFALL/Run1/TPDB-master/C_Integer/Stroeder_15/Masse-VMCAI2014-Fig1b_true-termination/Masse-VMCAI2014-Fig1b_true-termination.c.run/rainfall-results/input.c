#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    x = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = 100 - x;
    int new_rank2 = x;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    if (__VERIFIER_nondet_int() != 0) {
        x = -2 * x + 2;
    } else {
        x = -3 * x - 2;
    }
    // >>> Infill Assert <<<
    //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x <= 100));
    return 0;
}
