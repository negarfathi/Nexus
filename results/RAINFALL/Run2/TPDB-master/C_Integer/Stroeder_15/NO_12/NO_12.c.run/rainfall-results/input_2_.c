#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int j;
    j = 0;
    i = 0;
    
// >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = j - i;
    while (i <= j) {
// >>> Infill Update Begin <<<
        old_rank1 = new_rank1;

// >>> Infill Update End <<<
        if (j-i < 1) { j = j+2; }
        i = i+1;
        new_rank1 = j - i;

// >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i <= j));
    }
    
    return 0;
}


