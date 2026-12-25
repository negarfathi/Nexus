#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    int res;
    int min;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    res = 0;
    
    if (x < y) { min = x; }
    else { min = y; }
    
// >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = x - y;
// >>> Infill Update Begin <<<
    old_rank1 = new_rank1;

// >>> Infill Update End <<<
    y = y+1;
    res = res+1;
    if (x < y) { min = x; }
    else { min = y; }
    new_rank1 = x - y;

// >>> Infill Assert <<<
    //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
    //@ assert(new_rank1 >= 0 || !(min == y));
    }
    
    return 0;
}
