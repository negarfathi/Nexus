#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int up;
    i = __VERIFIER_nondet_int();
    up = 0;
    
    int old_rank1;
    int new_rank1 = i;
    while (0 <= i && i <= 10) {
        old_rank1 = new_rank1;
        if (i == 10) {
            up = 0;
        }
        if (i == 0) {
            up = 1;
        }
        if (up == 1) {
            i = i+1;
        } else {
            i = i-1;
        }
        new_rank1 = i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(0 <= i && i <= 10));
    }
    
    return 0;
}


