#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int q, y;
    q = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = q;
    while (q > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        if (y > 0) {
            q = q - y - 1;
        } else {
            q = q + y - 1;
        }
        new_rank1 = q;
        // >>> Infill Update End <<<
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(q > 0));
    }
    return 0;
}


