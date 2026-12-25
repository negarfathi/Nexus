#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int x,int y){
    c = 0;
    int old_rank1, new_rank1;
    new_rank1 = y - x;
    while ((x > 1) && (x < y)) {
        old_rank1 = new_rank1;

        x = x*x;
        c = c + 1;

        new_rank1 = y - x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 1 && x < y));
    }
    return 0;
}
