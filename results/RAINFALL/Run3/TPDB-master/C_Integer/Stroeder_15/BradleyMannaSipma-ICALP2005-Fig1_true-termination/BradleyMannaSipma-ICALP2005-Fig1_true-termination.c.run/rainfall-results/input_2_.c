#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, y, N;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    N = __VERIFIER_nondet_int();
    if (N < 536870912 && x < 536870912 && y < 536870912 && x >= -1073741824) {
        if (x + y >= 0) {
            long long old_rank1, old_rank2;
            long long new_rank1 = (long long)N - x;
            long long new_rank2 = 536870912LL - y + (long long)(N - x) * 536870912LL;
            while (x <= N) {
                old_rank1 = new_rank1;
                old_rank2 = new_rank2;
                if (__VERIFIER_nondet_int() != 0) {
                    x = 2 * x + y;
                    y = y + 1;
                } else {
                    x = x + 1;
                }
                new_rank1 = (long long)N - x;
                new_rank2 = 536870912LL - y + (long long)(N - x) * 536870912LL;
                //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
                //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x <= N));
            }
        }
    }
    return 0;
}


