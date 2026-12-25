#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i, x, y;
    i = 0;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    if (x!=0) {
        int old_rank1;
        int new_rank1 = x;
        while (x > 0 && y > 0) {
            old_rank1 = new_rank1;

            i = i + 1;
            x = (x - 1)- (y - 1);
            new_rank1 = x;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x > 0 && y > 0));
        }
    }
    return 0;
}


