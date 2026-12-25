#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, r;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    r = 1;
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = y;
    while (y > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        r = r*x;
        y = y - 1;
        new_rank1 = y;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(y > 0));
    }
    return 0;
}


