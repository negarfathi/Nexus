#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int w;
    i = __VERIFIER_nondet_int();
    w = 5;
    
    int old_rank1;
    int new_rank1 = (i >= 0 ? i : -i);
    while (i != 0) {
        old_rank1 = new_rank1;
        if (i < -w) {
            i = i-1;
            i = i*(-1);
        } else {
            if (i > w) {
                i = i+1;
                i = i*(-1);
            } else {
                i = 0;
            }
        }
        new_rank1 = (i >= 0 ? i : -i);
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i != 0));
    }
    
    return 0;
}


