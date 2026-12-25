#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int i){
    z = 0;
    i = x;
    if (y > 0 && x > 0) {
        int old_rank1;
        int new_rank1 = i;
        while (i > 0) {
            old_rank1 = new_rank1;
            i = i - 1;
            z = z + 1;
            new_rank1 = i;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(i > 0));
        }
        while (i < y) {
            i = i + 1;
            z = z - 1;
        }
    }
    return 0;
}


