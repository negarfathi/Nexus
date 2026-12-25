#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int a;
    int b;
    a = - __VERIFIER_nondet_int();
    b = - __VERIFIER_nondet_int();
    
    int old_rank1, old_rank2;
    int new_rank1 = a - b;
    int new_rank2 = a;
    
    while (a > b) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        b = b + a;
        a = a + 1;

        new_rank1 = a - b;
        new_rank2 = a;

        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(a > b));
    }
    
    return 0;
}


