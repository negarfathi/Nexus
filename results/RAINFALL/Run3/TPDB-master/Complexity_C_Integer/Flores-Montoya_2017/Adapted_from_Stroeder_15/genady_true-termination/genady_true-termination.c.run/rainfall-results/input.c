#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j){
    j = 1;
    i = 10000;
    int old_rank1;
    int new_rank1 = i - j;
    while (i-j >= 1) {
        old_rank1 = new_rank1;
        j = j + 1;
        i = i - 1;
        new_rank1 = i - j;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i - j >= 1));
    }
    return 0;
}


