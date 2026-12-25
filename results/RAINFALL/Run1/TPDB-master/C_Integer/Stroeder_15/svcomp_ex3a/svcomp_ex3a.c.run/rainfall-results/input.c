#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int c, x;
    x = __VERIFIER_nondet_int();
    c = 0;
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = 100 - x;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    // >>> Infill Update End <<<
    x = x*x;
    c = c + 1;
    // >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(x > 1 && x < 100));
    }
    return 0;
}
