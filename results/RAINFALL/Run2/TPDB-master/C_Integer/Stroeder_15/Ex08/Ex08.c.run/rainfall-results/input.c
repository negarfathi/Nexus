#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int i;
    int up;
    i = __VERIFIER_nondet_int();
    up = 0;
    
// >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = i;
// >>> Infill Update Begin <<<
    old_rank1 = (up==0? i : 10-i);
// >>> Infill Update End <<<
    if (i == 1) {
        up = 1;
    }
    if (i == 10) {
        up = 0;
    }
    if (up == 1) {
        i = i+1;
    } else {
        i = i-1;
    }
    new_rank1 = (up==0? i : 10-i);
// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(i > 0));
    }
    
    return 0;
}
