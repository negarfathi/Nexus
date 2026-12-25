#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z,int tx){
    int old_rank1, old_rank2;
    int new_rank1 = z + 1 + (tx - y);
    int new_rank2 = x - y;
    while (x >= y && x <= tx + z) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (__VERIFIER_nondet_int() != 0) {
            z = z - 1;
            tx = x;
            x = __VERIFIER_nondet_int();
        } else {
            y = y + 1;
        }
        new_rank1 = z + 1 + (tx - y);
        new_rank2 = x - y;
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(x >= y && x <= tx + z));
    }
    return 0;
}
