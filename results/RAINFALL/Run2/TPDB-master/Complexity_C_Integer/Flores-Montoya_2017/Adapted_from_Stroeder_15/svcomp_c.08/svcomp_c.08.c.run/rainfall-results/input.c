#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int c,int i,int j){
    c = 0;
    int old_rank1;
    int new_rank1 = i;
    while (i >= 0) {
        old_rank1 = new_rank1;

        j = 0;
        while (j <= i - 1) {
            j = j + 1;
            c = c + 1;
        }
        i = i - 1;
        new_rank1 = i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i >= 0));
    }
    return 0;
}
