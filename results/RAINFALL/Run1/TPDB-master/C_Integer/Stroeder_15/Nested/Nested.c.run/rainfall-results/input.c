#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int j;
    i = 0;
    j = 3;
    
    // >>> Infill Define <<<
    int old_rank1, new_rank1;
    new_rank1 = 10 - i;
    // >>> Infill Update Begin <<<
    while (i < 10) {
        old_rank1 = new_rank1;
        while (j < 12) {
            j = j-1;
            j = j+2;
        }
        i = i+1;
        // >>> Infill Update End <<<
        new_rank1 = 10 - i;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(i < 10));
    }
    
    return 0;
}
