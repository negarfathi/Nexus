#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int res){
    res = 0;
    int old_rank1;
    int new_rank1 = x + y;
    while (x > 0 && y > 0) {
        old_rank1 = new_rank1;
        x = x-1;
        y = y-1;
        new_rank1 = x + y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > 0 && y > 0));
    }
    while (x > 0) {
        y = y+1;
        res = res+1;
        while (x > 0 && y > 0) {
            x = x-1;
            y = y-1;
        }
    }
    return 0;
}

