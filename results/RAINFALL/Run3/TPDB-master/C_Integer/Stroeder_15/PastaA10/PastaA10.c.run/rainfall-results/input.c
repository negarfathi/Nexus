#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    
    // >>> Infill Define <<<
    int old_rank1;
    int new_rank1 = (x > y) ? (x - y) : (y - x);
    // >>> Infill Update Begin <<<
    while (x != y) {
        old_rank1 = new_rank1;
        if (x > y) {
            y = y+1;
        } else {
            x = x+1;
        }
        // >>> Infill Update End <<<
        new_rank1 = (x > y) ? (x - y) : (y - x);
        // >>> Infill Assert <<<
        //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
        //@ assert(new_rank1 >= 0 || !(x != y));
    }
    
    return 0;
}


