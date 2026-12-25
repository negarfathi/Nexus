#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    x = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = x - 5;
    int new_rank2 = (x <= 5 ? -2*x*x + 13*x : 0);
    // >>> Infill Update Begin <<<
    while (x > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        // >>> Infill Update End <<<
        x = -2*x + 10;
        new_rank1 = x - 5;
        new_rank2 = (x <= 5 ? -2*x*x + 13*x : 0);
        // >>> Infill Assert <<<
        //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
        //@ assert((new_rank2 >= 0) || !(x > 0));
    }
    return 0;
}


