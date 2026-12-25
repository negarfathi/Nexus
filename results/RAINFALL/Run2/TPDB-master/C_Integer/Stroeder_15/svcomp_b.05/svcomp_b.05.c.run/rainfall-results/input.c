#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, tmp;
    x = __VERIFIER_nondet_int();
    tmp = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = x;
    while ((x > 0) && (x == 2*tmp)) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        x = x - 1;
        tmp = __VERIFIER_nondet_int();
        new_rank1 = x;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0 && x == 2*tmp));
    }
    return 0;
}
