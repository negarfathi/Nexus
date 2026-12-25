#include <stdlib.h>

extern int __VERIFIER_nondet_int(void);

int main() {
    int x;
    int y;
    int res;
    x = __VERIFIER_nondet_int();
    y = __VERIFIER_nondet_int();
    res = 0;
    
    while (x > 0 && y > 0) {
        x = x-1;
        y = y-1;
    }
    
    while (x > 0) {
        y = y+1;
        res = res+1;
        // >>> Infill Define <<<
        int old_rank1, new_rank1;
        new_rank1 = x + y;
        // >>> Infill Update Begin <<<
        old_rank1 = new_rank1;
        // >>> Infill Update End <<<
        new_rank1 = x + y;
        // >>> Infill Assert <<<
        /* no assertions needed here */
        while (x > 0 && y > 0) {
            // >>> Infill Update Begin <<<
            old_rank1 = new_rank1;
            // >>> Infill Update End <<<
            x = x-1;
            y = y-1;
            new_rank1 = x + y;
            // >>> Infill Assert <<<
            //@ assert(old_rank1 > new_rank1 && old_rank1 >= 0);
            //@ assert(new_rank1 >= 0 || !(x > 0 && y > 0));
        }
    }
    
    return 0;
}
