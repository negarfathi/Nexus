#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int k, i, j, n;
    k = __VERIFIER_nondet_int();
    i = __VERIFIER_nondet_int();
    j = __VERIFIER_nondet_int();
    n = __VERIFIER_nondet_int();
    if (k >= 1) {
        i = 0;
        int old_rank1, new_rank1 = n - i;
        while (i < n) {
            old_rank1 = new_rank1;
            j = 0;
            while (j <= i) {
                j = j + k;
            }
            i = i + 1;
            new_rank1 = n - i;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(i < n));
        }
    }
    return 0;
}
