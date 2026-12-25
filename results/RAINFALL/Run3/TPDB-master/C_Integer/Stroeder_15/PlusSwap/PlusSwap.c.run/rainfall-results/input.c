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
    
    int old_rank1, new_rank1;
    new_rank1 = y + (x >= 0 ? x : -x);
    while (y > 0) {
        old_rank1 = new_rank1;

        z = x;
        x = y-1;
        y = z;
        res = res+1;

        new_rank1 = y + (x >= 0 ? x : -x);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(y > 0));
    }
    
    res = res + x;
    
    return 0;
}
