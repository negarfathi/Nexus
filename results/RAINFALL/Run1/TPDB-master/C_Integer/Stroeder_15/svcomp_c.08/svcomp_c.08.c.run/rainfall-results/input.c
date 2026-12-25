#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int c, i, j;
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    c = 0;
    // >>> Infill Define <<<
    int old_rank1, old_rank2;
    int new_rank1 = i;
    int new_rank2 = i - j + 1;
    // >>> Infill Update Begin <<<
    old_rank1 = new_rank1;
    old_rank2 = new_rank2;
    j = 0;
    while (j <= i - 1) {
        j = j + 1;
        c = c + 1;
    }
    i = i - 1;
    // >>> Infill Update End <<<
    new_rank1 = i;
    new_rank2 = i - j + 1;
    // >>> Infill Assert <<<
    //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
    //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i >= 0));
    //@ assert((new_rank2 >= 0) || !(j <= i-1));
    }
    return 0;
}
