#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int j;
    i = 0;
    j = 5;
    
    // no update needed
    //@ assert(100 - i >= 0);
    //@ assert(21 - j >= 0);
    //@ assert((100 - i >= 0) || !(i < 100));
    //@ assert((21 - j >= 0) || !(j < 21));
    int old_rank1, old_rank2;
    int new_rank1 = 100 - i;
    int new_rank2 = 21 - j;

    // no old values to save
    while (i < 100) { i = i+1; }
    
    while (j < 21) { j = j+3; }
    
    return 0;
}
