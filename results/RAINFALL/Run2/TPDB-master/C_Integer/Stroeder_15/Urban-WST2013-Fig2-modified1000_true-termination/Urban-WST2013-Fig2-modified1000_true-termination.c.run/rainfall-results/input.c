#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x1;
    int x2;
    x1 = __VERIFIER_nondet_int();
    x2 = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = 10 - x1;
    while (x1 <= 10) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        x2 = 1000;
        while (x2 > 1) {
            x2 = x2 - 1;
        }
        x1 = x1 + 1;
        new_rank1 = 10 - x1;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x1 <= 10));
    }
    return 0;
}
