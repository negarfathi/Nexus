#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int x,int y,int z){
    c = 0;
    int old_rank1, old_rank2;
    int new_rank1 = x - z;
    int new_rank2 = y - z;
    while (x > z) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        while (y > z) {
            y = y - 1;
            c = c + 1;
        }
        c = c + 1;
        x = x - 1;
        new_rank2 = y - z;
        new_rank1 = x - z;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert((new_rank1 >= 0) || !(x > z));
        //@ assert(old_rank2 >= new_rank2 && old_rank2 >= 0);
        //@ assert((new_rank2 >= 0) || !(y > z));
    }
    return 0;
}