#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int oldy){
    int old_rank1;
    int new_rank1 = x;
    while (x > 0 && y <= -oldy) {
        old_rank1 = new_rank1;
        x = y;
        oldy = y;
        y = __VERIFIER_nondet_int();
        new_rank1 = x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0 && y <= -oldy));
    }
    return 0;
}

