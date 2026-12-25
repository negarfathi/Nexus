#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x;
    // >>> Infill Update Begin <<<
    while (x >= 0) {
        old_rank1 = new_rank1;
        y = 1;
        while (y < x) {
            y = 2*y;
        }
        x = x - 1;
        // >>> Infill Update End <<<
        new_rank1 = x;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0));
    }
    return 0;
}
