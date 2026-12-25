#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int x){
    if (c >= 2) {
        int old_rank1;
        int new_rank1 = x + c;
        while (x + c >= 0) {
            old_rank1 = new_rank1;
            x = x - c;
            c = c + 1;
            new_rank1 = x + c;
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x + c >= 0));
        }
    }
    return 0;
}


