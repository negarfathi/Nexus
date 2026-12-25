#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int res){
    res = 0;
    int old_rank1;
    int new_rank1 = x;
    while (x >= y && y > 0) {
        old_rank1 = new_rank1;
        x = x-y;
        res = res + 1;
        new_rank1 = x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= y && y > 0));
    }
    return 0;
}

