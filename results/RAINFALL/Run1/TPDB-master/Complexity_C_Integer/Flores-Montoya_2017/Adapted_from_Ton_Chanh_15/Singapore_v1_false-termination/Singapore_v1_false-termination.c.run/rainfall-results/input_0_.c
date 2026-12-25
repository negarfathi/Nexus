#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    if (x + y > 0) {
        int old_rank1, old_rank2;
        int new_rank1 = y;
        int new_rank2 = x;
        while (x > 0) {
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            x = x + x + y;
            y = y - 1;
            new_rank1 = y;
            new_rank2 = x;
            //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
            //@ assert((new_rank2 >= 0) || !(x > 0));
        }
    }
    return 0;
}


