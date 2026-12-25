#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int x,int y){
    x = 0;
    y = 0;
    if (i > 10) {
        x = 1;
    } else {
        y = 1;
    }
    int old_rank1;
    int new_rank1 = 0;
    while (x == y) {
        old_rank1 = new_rank1;
        new_rank1 = 0;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x == y));
    }
    return 0;
}


