#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x1,int x2){
    int old_rank1;
    int new_rank1 = 10 - x1;
    while (x1 <= 10) {
        old_rank1 = new_rank1;
        x2 = 1000;
        while (x2 > 1) {
            x2 = x2 -1;
        }
        x1 = x1 + 1;
        new_rank1 = 10 - x1;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x1 <= 10));
    }
    return 0;
}