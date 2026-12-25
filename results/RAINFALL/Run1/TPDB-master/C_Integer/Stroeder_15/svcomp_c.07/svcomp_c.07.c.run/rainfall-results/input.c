#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int c, i, j, k, tmp;
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    k = __VERIFIER_nondet_int();
    tmp = __VERIFIER_nondet_int();
    c = 0;
    // >>> Infill Define <<<
    int old_rank1, new_rank1 = (k - j) + (100 - i);
    while ((i <= 100) && (j <= k)) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        tmp = i;
        i = j;
        j = tmp + 1;
        k = k - 1;
        c = c + 1;
        new_rank1 = (k - j) + (100 - i);
        // >>> Infill Assert <<<
        //@ assert(old_rank1 >= 0 && new_rank1 >= 0 && old_rank1 > new_rank1);
        //@ assert((new_rank1 >= 0) || !(i <= 100 && j <= k));
    }
    return 0;
}
