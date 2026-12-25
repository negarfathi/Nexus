#include <stdlib.h>


extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    int z;
    int res;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    res = 0;
    
    int old_rank1, old_rank2;
    int new_rank1 = y;
    int new_rank2 = x;
    while (y > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;

        z = x;
        x = y-1;
        y = z;
        res = res+1;

        new_rank1 = y;
        new_rank2 = x;
        //@ assert(((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2)) && old_rank1 >= 0  && old_rank2 >= 0);
        //@ assert((new_rank1 >= 0  && new_rank2 >= 0) || !(y > 0));
    }
    
    res = res + x;
    
    return 0;
}


