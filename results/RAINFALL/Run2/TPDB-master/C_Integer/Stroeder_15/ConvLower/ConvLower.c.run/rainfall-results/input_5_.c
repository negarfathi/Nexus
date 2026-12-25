#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = __VERIFIER_nondet_int();
    
    int old_rank1;
    int new_rank1 = i - 5;
    while (i > 5) {
        old_rank1 = new_rank1;
        if (i != 10) {
            i = i-1;
        }
        new_rank1 = i - 5;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i > 5));
    }
    
    return 0;
}


