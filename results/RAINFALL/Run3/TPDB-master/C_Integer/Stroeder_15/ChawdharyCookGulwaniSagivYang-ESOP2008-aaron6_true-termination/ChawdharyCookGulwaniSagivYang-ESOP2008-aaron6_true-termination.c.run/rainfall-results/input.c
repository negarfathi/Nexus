#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x, tx, y, ty, n;
    x = __VERIFIER_nondet_int();
    tx = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    ty = __VERIFIER_nondet_int();
    n = __VERIFIER_nondet_int();
    if (x + y >= 0) {
        int new_rank1 = n - x;
        int new_rank2 = y - ty;
        while (x <= n && x >= 2 * tx + y && y >= ty + 1 && x >= tx + 1) {
            int old_rank1 = new_rank1;
            int old_rank2 = new_rank2;
            if (__VERIFIER_nondet_int() != 0) {
                tx = x;
                ty = y;
                x = __VERIFIER_nondet_int();
                y = __VERIFIER_nondet_int();
            } else {
                tx = x;
                x = __VERIFIER_nondet_int();
            }
            new_rank1 = n - x;
            new_rank2 = y - ty;
            //@ assert((old_rank1 > new_rank1) && old_rank1 >= 0 && old_rank2 >= 0);
            //@ assert(new_rank1 >= 0 && new_rank2 >= 0 || !(x <= n && x >= 2 * tx + y && y >= ty + 1 && x >= tx + 1));
        }
    }
    return 0;
}
