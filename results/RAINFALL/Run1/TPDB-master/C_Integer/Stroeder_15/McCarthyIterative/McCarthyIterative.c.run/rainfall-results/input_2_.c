#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int c;
    x = __VERIFIER_nondet_int();
    c = 1;
    
    int old_rank1;
    int new_rank1 = c + ((x <= 100) ? (100 - x) : 0);
    while (c > 0) {
        old_rank1 = new_rank1;
        if (x > 100) {
            x = x - 10;
            c = c - 1;
        } else {
            x = x + 11;
            c = c + 1;
        }
        new_rank1 = c + ((x <= 100) ? (100 - x) : 0);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(c > 0));
    }
    
    return 0;
}


