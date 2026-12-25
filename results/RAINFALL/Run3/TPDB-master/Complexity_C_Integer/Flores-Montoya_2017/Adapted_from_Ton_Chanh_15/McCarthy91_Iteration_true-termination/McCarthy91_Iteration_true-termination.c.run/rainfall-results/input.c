#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int n){
    c = 1;
    int old_rank1;
    int new_rank1 = c + ((n <= 100) ? (100 - n) : 0) + (c > 0 ? 1 : 0);
    while (c > 0) {
        old_rank1 = new_rank1;
        if (n > 100) {
            n = n - 10;
            c = c - 1;
        } else {
            n = n + 11;
            c = c + 1;
        }
        new_rank1 = c + ((n <= 100) ? (100 - n) : 0) + (c > 0 ? 1 : 0);
        //@ assert(old_rank1 >= 0);
        //@ assert(new_rank1 >= 0);
        //@ assert(old_rank1 > new_rank1);
        //@ assert(new_rank1 >= 0 || !(c > 0));
    }
    return 0;
}