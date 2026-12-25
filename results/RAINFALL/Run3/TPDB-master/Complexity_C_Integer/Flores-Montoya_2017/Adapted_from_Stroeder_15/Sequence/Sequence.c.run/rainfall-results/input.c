#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j){
    i = 0;
    j = 5;
    int old_rank1, new_rank1, old_rank2, new_rank2;
    new_rank1 = 100 - i;
    new_rank2 = 21 - j;
    //@ assert(new_rank1 >= 0 || !(i < 100));
    //@ assert(new_rank2 >= 0 || !(j < 21));
    while (i < 100) {
        old_rank1 = new_rank1;
        i = i+1;
        new_rank1 = 100 - i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < 100));
    }
    old_rank2 = new_rank2;
    while (j < 21) {
        old_rank2 = new_rank2;
        j = j+3;
        new_rank2 = 21 - j;
        //@ assert(old_rank2 > new_rank2 && old_rank2 >= 0);
        //@ assert(new_rank2 >= 0 || !(j < 21));
    }
    return 0;
}