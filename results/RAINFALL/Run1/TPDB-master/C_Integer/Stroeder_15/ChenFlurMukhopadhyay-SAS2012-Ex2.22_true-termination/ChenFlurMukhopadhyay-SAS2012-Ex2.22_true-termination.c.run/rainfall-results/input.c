#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, oldy;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = x;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    x = y;
    oldy = y;
    y = __VERIFIER_nondet_int();
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x > 0 && y <= -oldy));
    }
    return 0;
}
