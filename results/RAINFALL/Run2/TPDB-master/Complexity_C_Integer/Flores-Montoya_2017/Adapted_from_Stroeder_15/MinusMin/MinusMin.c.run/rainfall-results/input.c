#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int res,int min){
    res = 0;
    if (x < y) { min = x; }
    else { min = y; }
    int old_rank1;
    int new_rank1 = x - y + 1;
    while (min == y) {
        old_rank1 = new_rank1;
        y = y+1;
        res = res+1;
        if (x < y) { min = x; }
        else { min = y; }
        new_rank1 = x - y + 1;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(min == y));
    }
    return 0;
}


