#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = y - x;
    int new_rank2 = y - 2 * x + 1;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    // >>> Infill Update End <<<
    x = 2 * x;
    y = y + 1;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
    //@ assert(new_rank1 >= 0 && new_rank2 >= 0 || !(x > 0 && x < y));
    return 0;
}
