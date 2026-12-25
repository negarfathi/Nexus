#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int a;
    int b;
    a = - __VERIFIER_nondet_int();
    b = - __VERIFIER_nondet_int();
    
    int old_rank1;
    int new_rank1 = a*a - 3*a - 2*b + 4;
    while (a > b) {
        old_rank1 = new_rank1;
        b = b + a;
        a = a + 1;
        new_rank1 = a*a - 3*a - 2*b + 4;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(a > b));
    }
    
    return 0;
}


