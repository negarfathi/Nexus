#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    int old_rank1, new_rank1 = x;
    while (x >= 0 && y > 0) {
        old_rank1 = new_rank1;
        y = 1;
        while (x > y && y > 0) {
            y = 2*y;
        }
        x = x - 1;
        new_rank1 = x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0 && y > 0));
    }
    return 0;
}
