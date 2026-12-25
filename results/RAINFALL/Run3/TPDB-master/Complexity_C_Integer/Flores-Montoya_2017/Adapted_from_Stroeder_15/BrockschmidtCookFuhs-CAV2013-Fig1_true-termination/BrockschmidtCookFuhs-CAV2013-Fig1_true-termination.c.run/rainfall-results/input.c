#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int n){
    int old_rank1, new_rank1;
    new_rank1 = n - i;
    while (i < n) {
        old_rank1 = new_rank1;
        j = 0;
        while (j <= i) {
            j = j + 1;
        }
        i = i + 1;
        new_rank1 = n - i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < n));
    }
    return 0;
}
