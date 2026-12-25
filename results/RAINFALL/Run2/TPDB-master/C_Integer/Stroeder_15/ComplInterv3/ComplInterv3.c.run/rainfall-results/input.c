#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();
    
    int old_rank1, new_rank1 = abs(i);
    while (i != 0) {
        old_rank1 = new_rank1;
        if (i > 5) {
            i = i+1;
        } else {
            if (i < -5) {
                i = i-1;
            } else {
                i = 0;
            }
        }
        new_rank1 = abs(i);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i != 0));
    }

    return 0;
}
