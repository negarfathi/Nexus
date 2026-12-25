#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    
    int old_rank1;
    int new_rank1 = x;
    while (x >= 0) {
        old_rank1 = new_rank1;

        x = x+1;
        y = 1;
        while (x >= y) {
            y = y+1;
        }
        x = x-2;
        new_rank1 = x;

        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x >= 0));
    }
    
    return 0;
}
