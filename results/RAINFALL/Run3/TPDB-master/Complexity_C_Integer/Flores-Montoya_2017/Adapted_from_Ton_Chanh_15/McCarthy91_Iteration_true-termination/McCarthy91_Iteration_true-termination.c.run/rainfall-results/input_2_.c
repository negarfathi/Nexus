#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int n){
    c = 1;
    int old_rank1, old_rank2;
    int new_rank1 = (n <= 100) ? (100 - n) : 0;
    int new_rank2 = c;
    while (c > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        if (n > 100) {
            n = n - 10;
            c = c - 1;
        } else {
            n = n + 11;
            c = c + 1;
        }
        new_rank1 = (n <= 100) ? (100 - n) : 0;
        new_rank2 = c;
        //@ assert(old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(c > 0));
    }
    return 0;
}


