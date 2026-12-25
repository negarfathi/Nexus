#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int n,int b){
    int old_rank1, old_rank2;
    int new_rank1 = (b == 0 ? n - y : 0);
    int new_rank2 = x + y;
    while (x >= 0 && 0 <= y && y <= n) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (b == 0) {
            y = y + 1;
            if (__VERIFIER_nondet_int() != 0) {
                b = 1;
            }
        } else {
            y = y - 1;
            if (__VERIFIER_nondet_int() != 0) {
                x = x - 1;
                b = 0;
            }
        }
        new_rank1 = (b == 0 ? n - y : 0);
        new_rank2 = x + y;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0 && 0 <= y && y <= n));
    }
    return 0;
}


