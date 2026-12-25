#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    i = 0;
    
    int old_rank1;
    int new_rank1 = (i < 100) ? (100 - i) : 0;
    while (i < 100) {
        old_rank1 = new_rank1;
        i = i+0;
        new_rank1 = (i < 100) ? (100 - i) : 0;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < 100));
    }

    return 0;
}


