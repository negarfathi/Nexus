#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j,int c){
    c = 0;
    i = 0;
    int old_rank1, old_rank2;
    int new_rank1, new_rank2;
    new_rank1 = 10 - i;
    new_rank2 = 12 - 3;
    while (i < 10) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        j = 3;
        while (j < 12) {
            j = j - 1;
            c = c + 1;
            j = j + 2;
        }
        i = i + 1;
        new_rank1 = 10 - i;
        new_rank2 = 12 - j;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(i < 10));
        //@ assert(new_rank2 >= 0 || !(j < 12));
    }
    return 0;
}
