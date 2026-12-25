#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int n;
    int i;
    int j;
    int t;
    n = __VERIFIER_nondet_int();
    i = 0;
    j = 1;
    t = 0;
    
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = (j != n) ? (n - j) : 0;
    // >>> Infill Define <<<
    while (j != n) {
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update Begin <<<
        t = j+i;
        i = j;
        j = t;
        // >>> Infill Update End <<<
        new_rank1 = (j != n) ? (n - j) : 0;
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(j != n));
    }
    
    return 0;
}


