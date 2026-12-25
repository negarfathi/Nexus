#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int t){
    int old_rank1, new_rank1 = x - y;
    while (x > y) {
        old_rank1 = new_rank1;

        t = x;
        x = y;
        y = t;

        new_rank1 = x - y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > y));
    }
    return 0;
}