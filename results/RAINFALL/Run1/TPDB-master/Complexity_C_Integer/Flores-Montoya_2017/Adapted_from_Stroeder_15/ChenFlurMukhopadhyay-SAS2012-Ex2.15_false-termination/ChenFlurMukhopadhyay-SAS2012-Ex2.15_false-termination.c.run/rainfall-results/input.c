#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int foo(int x,int y){
    //@ assert(y < 0); // precondition ensuring termination
    int old_rank1;
    int new_rank1 = (x > 0) ? x : 0;
    while (x > 0) {
        old_rank1 = new_rank1;
        x = x + y;
        new_rank1 = (x > 0) ? x : 0;
        //@ assert(old_rank1 >= 0);
        //@ assert(new_rank1 >= 0);
        //@ assert(old_rank1 > new_rank1);
        //@ assert(new_rank1 >= 0 || !(x > 0));
    }
    return 0;
}
