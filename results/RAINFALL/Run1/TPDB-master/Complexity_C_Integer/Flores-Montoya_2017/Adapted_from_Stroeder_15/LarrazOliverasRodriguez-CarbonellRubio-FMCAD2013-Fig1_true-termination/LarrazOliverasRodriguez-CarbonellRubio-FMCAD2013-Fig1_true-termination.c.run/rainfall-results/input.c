#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y,int z){
    if (x <= 10000 && x >= -10000 && y <= 10000 && z <= 10000) {
        int old_rank1, old_rank2;
        int new_rank1 = x + z;
        int new_rank2 = y;
        while (y >= 1) {
            old_rank1 = new_rank1;
            old_rank2 = new_rank2;
            x = x - 1;
            while (y < z) {
                x = x + 1;
                z = z - 1;
            }
            y = x + y;
            new_rank1 = x + z;
            new_rank2 = y;
            //@ assert((old_rank1 >= 0 && old_rank1 > new_rank1) || (new_rank1 < 0 && old_rank1 < 0 && old_rank2 >= 0 && old_rank2 > new_rank2));
            //@ assert((new_rank2 >= 0) || !(y >= 1));
        }
    }
    return 0;
}
