#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int c;
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    c = 0;
    if (y > 0) {
        // >>> Infill Define <<<
        int old_rank1;
        int new_rank1 = x;
        // >>> Infill Define End <<<
        while (x > 0) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update Begin End <<<
            if (x > y) {
                x = y;
            } else {
                x = x - 1;
            }
            c = c + 1;
            // >>> Infill Update End <<<
            new_rank1 = x;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x > 0));
            // >>> Infill Assert End <<<
        }
    }
    return 0;
}


