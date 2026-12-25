#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int m,int n){
    if (m > 0 && n > m) {
        i = n;
        int old_rank1;
        int new_rank1 = i;
        while (i > 0) {
            old_rank1 = new_rank1;
            if (i < m) {
                i = i - 1;
            } else {
                i = i - m;
            }
            new_rank1 = i;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(i > 0));
        }
    }
    return 0;
}


