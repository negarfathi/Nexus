#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int c, flag, x, y, z;
    c = 0;
    flag = 1;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    z = __VERIFIER_nondet_int();
    int old_rank1;
    int new_rank1 = z - y;
    while ((y < z) && (flag > 0)) {
        old_rank1 = new_rank1;
        if ((y > 0) && (x > 1)) {
            y = x * y;
        } else {
            if ((y > 0) && (x < -1)) {
                y = -x * y;
            } else {
                flag = 0;
            }
        }
        c = c + 1;
        new_rank1 = z - y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(y < z && flag > 0));
    }
    return 0;
}


