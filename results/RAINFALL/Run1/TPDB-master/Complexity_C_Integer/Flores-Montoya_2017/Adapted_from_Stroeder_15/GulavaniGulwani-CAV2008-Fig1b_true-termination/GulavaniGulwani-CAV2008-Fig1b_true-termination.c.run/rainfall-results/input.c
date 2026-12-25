#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int i,int n,int m){
    while (x < n) {
        i = i + 1;
        x = x + 1;
    }
    int old_rank1;
    int new_rank1 = m - x;
    while (x < m) {
        old_rank1 = new_rank1;

        i = i + 1;
        x = x + 1;
        new_rank1 = m - x;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x < m));
    }
    return 0;
}
