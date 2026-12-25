#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int n){
    x = n;
    if (x >= 0) {
        int old_rank1, old_rank2;
        int new_rank1 = x;
        int new_rank2 = 0;
        while (x >= 0) {
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            y = 1;
            if (y < x) {
                while (y < x) {
                    y = 2*y;
                }
            }
            x = x - 1;
            new_rank1 = x;
            new_rank2 = y;
            //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
            //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= 0));
        }
    }
    return 0;
}