#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int i,int j){
    i = 0;
    j = 5;
    int old_rank1, new_rank1;
    int old_rank2, new_rank2;
    new_rank1 = 100 - i;
    new_rank2 = 21 - j;
    old_rank1 = new_rank1 + 1;
    old_rank2 = new_rank2 + 1;
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i < 100));
    //@ assert(old_rank2 > new_rank2 && old_rank2 >= 0);
    //@ assert(new_rank2 >= 0 || !(j < 21));
    while (i < 100) { i = i+1; }
    new_rank1 = 100 - i;
    new_rank2 = 21 - j;
    while (j < 21) { j = j+3; }
    return 0;
}