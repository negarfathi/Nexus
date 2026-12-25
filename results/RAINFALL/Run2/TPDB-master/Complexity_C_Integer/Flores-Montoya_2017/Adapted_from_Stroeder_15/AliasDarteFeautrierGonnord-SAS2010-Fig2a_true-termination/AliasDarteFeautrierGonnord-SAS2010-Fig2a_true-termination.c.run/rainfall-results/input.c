#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    int old_rank1;
    int new_rank1 = x;
    while (x >= 2) {
        old_rank1 = new_rank1;

        x = x - 1;
        y = y + x;
        while (y >= x && __VERIFIER_nondet_int() != 0) {
            y = y - 1;
        }
        x = x - 1;
        y = y - x;
        new_rank1 = x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 2));
    }
    return 0;
}
