#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int tmp){
    int old_rank1, new_rank1;
    new_rank1 = x - y;
    while (x > y) {
        old_rank1 = new_rank1;
        tmp = x;
        x = y;
        y = tmp;
        new_rank1 = x - y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > y));
    }
    return 0;
}
