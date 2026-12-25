#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i){
    int old_rank1;
    int new_rank1 = (i <= 0) ? -i : 0;
    while(5<8) {
        old_rank1 = new_rank1;
        i = i+1;
        new_rank1 = (i <= 0) ? -i : 0;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(5<8));
    }
    return 0;
}

