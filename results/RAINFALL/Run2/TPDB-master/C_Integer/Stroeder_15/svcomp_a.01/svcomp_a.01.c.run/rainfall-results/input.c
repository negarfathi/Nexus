#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int c;
    int x, y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    c = 0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = x;
    int new_rank2 = x;
    while (x > 0) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        y = 0;
        while (y < x) {
            y = y + 1;
            c = c + 1;
        }
        x = x - 1;
        // >>> Infill Update End <<<
        new_rank1 = x;
        new_rank2 = 0;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(old_rank2 > new_rank2 && old_rank2 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0));
        //@ assert(new_rank2 >= 0 || !(x > 0));
    }
    return 0;
}
