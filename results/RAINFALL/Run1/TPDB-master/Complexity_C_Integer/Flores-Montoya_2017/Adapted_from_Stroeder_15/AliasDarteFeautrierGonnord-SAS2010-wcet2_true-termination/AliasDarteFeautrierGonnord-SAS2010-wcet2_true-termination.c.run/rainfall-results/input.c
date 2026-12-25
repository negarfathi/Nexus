#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j){
    int old_rank1, old_rank2;
    int new_rank1 = 5 - i;
    int new_rank2 = 10 - j;
    while (i < 5) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        j = 0;
        while (i > 2 && j <= 9) {
            j = j + 1;
        }
        i = i + 1;
        new_rank1 = 5 - i;
        new_rank2 = 10 - j;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(i < 5));
    }
    return 0;
}