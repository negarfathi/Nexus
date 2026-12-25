#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    int res;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    res = 0;
    
    while (x > 0 && y > 0) {
        x = x-1;
        y = y-1;
    }
    
    int old_rank1, old_rank2;
    int new_rank1 = x;
    int new_rank2 = (y > 0) ? 0 : -y;
    while (x > 0) {
        old_rank1 = new_rank1;
        old_rank2 = new_rank2;
        y = y+1;
        res = res+1;
        while (x > 0 && y > 0) {
            x = x-1;
            y = y-1;
        }
        new_rank1 = x;
        new_rank2 = (y > 0) ? 0 : -y;
        //@ assert((old_rank1 > new_rank1) || (old_rank1 == new_rank1 && old_rank2 > new_rank2));
        //@ assert(new_rank1 >= 0 && new_rank2 >= 0 || !(x > 0));
    }
    
    return 0;
}
