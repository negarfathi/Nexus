#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int c, i, j, k, tmp;
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    k = __VERIFIER_nondet_int();
    tmp = __VERIFIER_nondet_int();
    c = 0;
    int old_rank1;
    int new_rank1 = (k - j) + (100 - i) + 1;
    //@ assert(new_rank1 >= 0 || !(i <= 100 && j <= k));
    while ((i <= 100) && (j <= k)) {
        old_rank1 = new_rank1;
        tmp = i;
        i = j;
        j = tmp + 1;
        k = k - 1;
        c = c + 1;
        new_rank1 = (k - j) + (100 - i) + 1;
        //@ assert(old_rank1 >= 0);
        //@ assert(old_rank1 > new_rank1);
        //@ assert(new_rank1 >= 0 || !(i <= 100 && j <= k));
    }
    return 0;
}


