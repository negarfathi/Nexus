#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int j;
    j = 100;
    i = 0;
    
    int old_rank1;
    int new_rank1 = j - i;
    while (i < j) {
        old_rank1 = new_rank1;
        if (51 < j) { i = i+1; j = j-1; }
        else { i = i-1; j = j+1; }
        new_rank1 = j - i;
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < j));
    }
    
    return 0;
}


