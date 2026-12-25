#include <stdlib.h>
extern int __VERIFIER_nondet_int(void);

int foo(int a,int b,int olda){
    int old_rank1, old_rank2;
    int new_rank1 = a;
    int new_rank2 = b;
    while (a >= 7) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        olda = a;
        a = b;
        b = olda + 1;
        new_rank1 = a;
        new_rank2 = b;
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert(old_rank1 >= 0 && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0 && new_rank2 >= 0) || !(a >= 7));
    }
    return 0;
}


