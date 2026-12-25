#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int x){
    if (c == 0) {
        int old_rank1, new_rank1 = x;
        while (x >= 0) {
            old_rank1 = new_rank1;
            x = x + c;
            new_rank1 = x;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x >= 0));
        }
    }
    return 0;
}