#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int c, x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    c = 0;
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = x;
    while (x >= 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        y = 1;
        while (x > y) {
            y = 2*y;
            c = c + 1;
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
