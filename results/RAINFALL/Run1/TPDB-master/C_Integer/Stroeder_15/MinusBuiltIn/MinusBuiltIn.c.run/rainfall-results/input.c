#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    int res;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    res = 0;
    
    int old_rank1, new_rank1;
    new_rank1 = x - y;
    while (x > y) {
        old_rank1 = new_rank1;
        y = x+1;
        res = res+1;
        new_rank1 = x - y;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x > y));
    }
    
    return 0;
}
