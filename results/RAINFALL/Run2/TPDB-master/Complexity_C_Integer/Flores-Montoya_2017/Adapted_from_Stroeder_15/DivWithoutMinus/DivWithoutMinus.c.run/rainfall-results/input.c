#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int res){
    z = y;
    res = 0;
    int old_rank1, new_rank1 = y;
    while (z > 0 && (y == 0 || (y > 0 && x > 0))) {
        old_rank1 = new_rank1;
        if (y == 0) {
            res = res + 1;
            y = z;
        }
        else {
            x = x + 1;
            y = y - 1;
        }
        new_rank1 = y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(z > 0 && (y == 0 || (y > 0 && x > 0))));
    }
    return 0;
}