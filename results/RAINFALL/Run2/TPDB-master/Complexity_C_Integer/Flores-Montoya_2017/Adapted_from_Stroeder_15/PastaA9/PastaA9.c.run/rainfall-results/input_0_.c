#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    if (y > 0) {
        int old_rank1;
        int new_rank1 = x - z;
        while (x >= z) {
            old_rank1 = new_rank1;
            z = z + y;
            new_rank1 = x - z;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= z));
        }
    }
    return 0;
}


