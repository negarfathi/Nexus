#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int x,int y){
    c = 0;
    int old_rank1;
    int new_rank1 = (x - y) * (x - y);
    while (!(x == y)) {
        old_rank1 = new_rank1;
        if (x > y) {
            y = y + 1;
        } else {
            x = x + 1;
        }
        c = c + 1;
        new_rank1 = (x - y) * (x - y);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x != y));
    }
    return 0;
}

