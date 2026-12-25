#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int i){
    z = 0;
    i = x;
    if (y > 0 && x > 0) {
        while (i > 0) {
            i = i - 1;
            z = z + 1;
        }
        int old_rank1;
        int new_rank1 = y - i;
        while (i < y) {
            old_rank1 = new_rank1;
            i = i + 1;
            z = z - 1;
            new_rank1 = y - i;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(i < y));
        }
    }
    return 0;
}
