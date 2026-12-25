#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    if (2*y >= z) {
        int old_rank1;
        int new_rank1 = x;
        while (x >= 0 && z == 1) {
            old_rank1 = new_rank1;
            x = x - 2*y + 1;
            new_rank1 = x;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0 && z == 1));
        }
    }
    return 0;
}


