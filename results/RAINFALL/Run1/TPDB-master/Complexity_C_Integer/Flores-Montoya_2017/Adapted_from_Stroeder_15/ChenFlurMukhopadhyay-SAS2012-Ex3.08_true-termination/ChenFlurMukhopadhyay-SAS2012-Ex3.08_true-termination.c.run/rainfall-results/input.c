#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    int old_rank1, old_rank2;
    int new_rank1, new_rank2;
    new_rank1 = x - y;
    new_rank2 = -x;
    while (x - y > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        x = -x + y;
        y = z;
        z = z;
        z = z + 1;
        new_rank1 = x - y;
        new_rank2 = -x;
        //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
        //@ assert((new_rank2 >= 0) || !(x - y > 0));
    }
    return 0;
}
