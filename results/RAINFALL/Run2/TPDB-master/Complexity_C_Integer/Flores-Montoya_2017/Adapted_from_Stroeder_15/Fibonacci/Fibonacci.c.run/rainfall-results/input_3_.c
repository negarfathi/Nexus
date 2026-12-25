#include <stdlib.h>
extern int __VERIFIER_nondet_int(void);

int foo(int n,int i,int j,int t){
    i = 0;
    j = 1;
    t = 0;
    int old_rank1, old_rank2;
    int new_rank1 = (j <= n) ? (n - j) : 0;
    int new_rank2 = (j > n) ? (j - n) : 0;
    while (j != n) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        t = j+i;
        i = j;
        j = t;
        new_rank1 = (j <= n) ? (n - j) : 0;
        new_rank2 = (j > n) ? (j - n) : 0;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(j != n));
    }
    return 0;
}

